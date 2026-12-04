#include "Solver.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

	int checkCount = 0;
	int failureCount = 0;

	void check(const std::string& name, bool passed, const std::string& detail = std::string())
	{
		checkCount++;
		if (passed) {
			std::cout << "ok   " << name << "\n";
			return;
		}
		failureCount++;
		std::cout << "FAIL " << name;
		if (!detail.empty()) {
			std::cout << " -- " << detail;
		}
		std::cout << "\n";
	}

	std::string describe(double expected, double actual)
	{
		std::ostringstream out;
		out.precision(17);
		out << "expected " << expected << ", got " << actual;
		return out.str();
	}

	std::string describe(int expected, int actual)
	{
		std::ostringstream out;
		out << "expected " << expected << ", got " << actual;
		return out.str();
	}

	void checkClose(const std::string& name, double expected, double actual, double tolerance)
	{
		check(name, std::abs(expected - actual) <= tolerance, describe(expected, actual));
	}

	struct SilentProgress : ProgressSink {
		void Report(int) override {}
	};

	struct RecordingProgress : ProgressSink {
		std::vector<int> steps;
		void Report(int step) override { steps.push_back(step); }
	};

	SolverParameters makeParameters(size_t n, size_t m, double eps, int maxSteps, size_t threads)
	{
		SolverParameters parameters;
		parameters.n = n;
		parameters.m = m;
		parameters.eps = eps;
		parameters.maxSteps = maxSteps;
		parameters.threads = threads;
		return parameters;
	}

	double largestDifference(const matrix& left, const matrix& right)
	{
		double worst = 0;
		for (size_t j = 0; j < left.size(); j++) {
			for (size_t i = 0; i < left[j].size(); i++) {
				double difference = std::abs(left[j][i] - right[j][i]);
				if (difference > worst) {
					worst = difference;
				}
			}
		}
		return worst;
	}

	matrix filled(size_t rows, size_t columns, double seed)
	{
		matrix values;
		values.assign(rows, std::vector<double>(columns));
		for (size_t j = 0; j < rows; j++) {
			for (size_t i = 0; i < columns; i++) {
				values[j][i] = std::sin(seed + 0.37 * double(j) + 0.11 * double(i));
			}
		}
		return values;
	}

	matrix smallH()
	{
		return matrix{
			{ 0.0, 0.0, 0.0, 0.0 },
			{ 0.0, 1.0, 2.0, 0.0 },
			{ 0.0, 3.0, 4.0, 0.0 },
			{ 0.0, 0.0, 0.0, 0.0 } };
	}

	matrix smallR()
	{
		return matrix{
			{ 0.0, 0.0, 0.0, 0.0 },
			{ 0.0, 5.0, 6.0, 0.0 },
			{ 0.0, 7.0, 8.0, 0.0 },
			{ 0.0, 0.0, 0.0, 0.0 } };
	}

	struct OperatorConstants {
		double param_x;
		double param_y;
		double A;
	};

	OperatorConstants operatorConstants(const SolverParameters& parameters)
	{
		OperatorConstants constants;
		constants.param_x = -parameters.h() * parameters.h();
		constants.param_y = -parameters.k() * parameters.k();
		constants.A = -2 * (1 / constants.param_x + 1 / constants.param_y);
		return constants;
	}

	matrix interiorField(size_t n, size_t m, double seed)
	{
		matrix values;
		values.assign(m + 1, std::vector<double>(n + 1, 0.0));
		for (size_t j = 1; j < m; j++) {
			for (size_t i = 1; i < n; i++) {
				values[j][i] = std::sin(seed + 0.37 * double(j) + 0.11 * double(i));
			}
		}
		return values;
	}

	matrix exactSolutionOnGrid(const SolverParameters& parameters)
	{
		matrix V;
		V.assign(parameters.m + 1, std::vector<double>(parameters.n + 1));
		for (size_t j = 0; j <= parameters.m; j++) {
			for (size_t i = 0; i <= parameters.n; i++) {
				V[j][i] = ExactSolution(parameters.a + i * parameters.h(),
					parameters.c + j * parameters.k());
			}
		}
		return V;
	}

	double residualNormOfTheExactSolution(size_t n, size_t m)
	{
		SerialAlgorithm algorithm(1);
		SolverParameters parameters = makeParameters(n, m, 1e-12, 1, 1);
		OperatorConstants constants = operatorConstants(parameters);
		matrix V = exactSolutionOnGrid(parameters);
		matrix r;
		r.assign(m + 1, std::vector<double>(n + 1, 0.0));
		algorithm.calcDiscrepancy(r, V, constants.A, constants.param_x, constants.param_y,
			parameters.a, parameters.c, parameters.h(), parameters.k(), n, m);
		return ChebyshevNorma(r);
	}

	void testTheBoundaryFunctionsAgreeWithTheExactSolution()
	{
		const SolverParameters square;
		const double points[] = { -1.0, -0.6, -0.25, 0.0, 0.4, 0.75, 1.0 };

		bool left = true, right = true, bottom = true, top = true;
		for (double t : points) {
			left = left && std::abs(mu1(t) - ExactSolution(square.a, t)) <= 1e-15;
			right = right && std::abs(mu2(t) - ExactSolution(square.b, t)) <= 1e-15;
			bottom = bottom && std::abs(mu3(t) - ExactSolution(t, square.c)) <= 1e-15;
			top = top && std::abs(mu4(t) - ExactSolution(t, square.d)) <= 1e-15;
		}

		check("mu1 is the exact solution on the left edge", left);
		check("mu2 is the exact solution on the right edge", right);
		check("mu3 is the exact solution on the bottom edge", bottom);
		check("mu4 is the exact solution on the top edge", top);
	}

	void testTheRightSideIsTheLaplacianOfTheExactSolution()
	{
		struct Point { double x, y; };
		const Point points[] = { { -0.5, 0.25 }, { 0.0, 0.0 }, { 0.3, -0.7 }, { 0.8, 0.6 } };
		const double step = 1e-4;

		double worst = 0;
		for (Point point : points) {
			double laplacian =
				(ExactSolution(point.x + step, point.y) - 2 * ExactSolution(point.x, point.y)
					+ ExactSolution(point.x - step, point.y)) / (step * step)
				+ (ExactSolution(point.x, point.y + step) - 2 * ExactSolution(point.x, point.y)
					+ ExactSolution(point.x, point.y - step)) / (step * step);
			double deviation = std::abs(laplacian - RightSide(point.x, point.y));
			if (deviation > worst) {
				worst = deviation;
			}
		}

		check("the right side is the Laplacian of the exact solution", worst <= 1e-4,
			describe(0.0, worst));
	}

	void testTheSmallestEigenvalueApproachesTheContinuousOne()
	{
		const double continuous = PI * PI / 2.0;

		SolverParameters coarse = makeParameters(10, 10, 1e-7, 1, 1);
		SolverParameters fine = makeParameters(1000, 1000, 1e-7, 1, 1);
		double coarseValue = getLambdaMin(coarse.h(), coarse.k(), coarse.n, coarse.m);
		double fineValue = getLambdaMin(fine.h(), fine.k(), fine.n, fine.m);

		check("the smallest eigenvalue is positive", coarseValue > 0.0, describe(0.0, coarseValue));
		check("a fine grid reaches the continuous smallest eigenvalue",
			std::abs(fineValue - continuous) < 1e-5, describe(continuous, fineValue));
		check("a coarse grid stays just below the continuous one",
			coarseValue < continuous && coarseValue > 0.98 * continuous,
			describe(continuous, coarseValue));
	}

	void testTheDifferenceOperatorIsSymmetric()
	{
		SerialAlgorithm algorithm(1);
		SolverParameters parameters = makeParameters(17, 23, 1e-7, 1, 1);
		OperatorConstants constants = operatorConstants(parameters);
		matrix f = interiorField(parameters.n, parameters.m, 0.3);
		matrix g = interiorField(parameters.n, parameters.m, 1.7);

		matrix Af = algorithm.calcAh(f, constants.A, constants.param_x, constants.param_y,
			parameters.n, parameters.m);
		matrix Ag = algorithm.calcAh(g, constants.A, constants.param_x, constants.param_y,
			parameters.n, parameters.m);
		double left = algorithm.scalarProduct(Af, g, parameters.n, parameters.m);
		double right = algorithm.scalarProduct(f, Ag, parameters.n, parameters.m);

		check("the difference operator is symmetric",
			std::abs(left - right) <= 1e-9 * std::abs(left), describe(left, right));
	}

	void testTheDifferenceOperatorIsPositiveDefinite()
	{
		SerialAlgorithm algorithm(1);
		SolverParameters parameters = makeParameters(17, 23, 1e-7, 1, 1);
		OperatorConstants constants = operatorConstants(parameters);
		matrix f = interiorField(parameters.n, parameters.m, 0.3);
		matrix Af = algorithm.calcAh(f, constants.A, constants.param_x, constants.param_y,
			parameters.n, parameters.m);

		double quadraticForm = algorithm.scalarProduct(Af, f, parameters.n, parameters.m);
		double squaredNorm = algorithm.scalarProduct(f, f, parameters.n, parameters.m);
		double lambdaMin = getLambdaMin(parameters.h(), parameters.k(), parameters.n, parameters.m);

		check("the quadratic form is positive", quadraticForm > 0.0, describe(0.0, quadraticForm));
		check("the Rayleigh quotient is at least the smallest eigenvalue",
			quadraticForm / squaredNorm >= lambdaMin,
			describe(lambdaMin, quadraticForm / squaredNorm));

		matrix zero;
		zero.assign(parameters.m + 1, std::vector<double>(parameters.n + 1, 0.0));
		matrix Azero = algorithm.calcAh(zero, constants.A, constants.param_x, constants.param_y,
			parameters.n, parameters.m);
		checkClose("the quadratic form of a zero field is zero",
			0.0, algorithm.scalarProduct(Azero, zero, parameters.n, parameters.m), 0.0);
	}

	void testTheResidualOfTheExactSolutionIsSecondOrder()
	{
		double coarse = residualNormOfTheExactSolution(20, 20);
		double middle = residualNormOfTheExactSolution(40, 40);
		double fine = residualNormOfTheExactSolution(80, 80);

		check("the exact solution leaves a small residual on a 20 by 20 grid",
			coarse < 0.1, describe(0.1, coarse));
		check("halving the step quarters the residual once",
			coarse / middle >= 3.6 && coarse / middle <= 4.4, describe(4.0, coarse / middle));
		check("halving the step quarters the residual again",
			middle / fine >= 3.6 && middle / fine <= 4.4, describe(4.0, middle / fine));
	}

	void testTheSolverErrorIsSecondOrder()
	{
		SilentProgress silent;
		double coarse = SolveSerial(makeParameters(20, 20, 1e-12, 20000, 1), silent).error;
		double middle = SolveSerial(makeParameters(40, 40, 1e-12, 20000, 1), silent).error;
		double fine = SolveSerial(makeParameters(80, 80, 1e-12, 20000, 1), silent).error;

		check("halving the step quarters the error once",
			coarse / middle >= 3.6 && coarse / middle <= 4.4, describe(4.0, coarse / middle));
		check("halving the step quarters the error again",
			middle / fine >= 3.6 && middle / fine <= 4.4, describe(4.0, middle / fine));
	}

	void testScalarProductCoversTheInteriorOnly()
	{
		SerialAlgorithm algorithm(1);
		matrix left = smallH();
		matrix right = smallR();
		right[0][0] = 1000.0;
		right[3][3] = 1000.0;

		checkClose("the scalar product sums the interior nodes",
			70.0, algorithm.scalarProduct(left, right, 3, 3), 0.0);
	}

	void testCalcAhAppliesTheDifferenceOperator()
	{
		SerialAlgorithm algorithm(1);
		matrix H = smallH();
		matrix Ah = algorithm.calcAh(H, 12.0, -0.25, -0.5, 3, 3);

		checkClose("calcAh at the first interior node", -2.0, Ah[1][1], 0.0);
		checkClose("calcAh at the second interior node", 12.0, Ah[1][2], 0.0);
		checkClose("calcAh at the third interior node", 18.0, Ah[2][1], 0.0);
		checkClose("calcAh at the fourth interior node", 32.0, Ah[2][2], 0.0);
		checkClose("calcAh leaves the boundary at zero", 0.0, Ah[0][1], 0.0);
	}

	void testCalcAhhIsTheOperatorAppliedToTheDirection()
	{
		SerialAlgorithm algorithm(1);
		matrix H = smallH();

		checkClose("calcAhh pairs A h with h",
			204.0, algorithm.calcAhh(H, 12.0, -0.25, -0.5, 3, 3), 0.0);
	}

	void testCalcBettaDividesByThePreviousAhh()
	{
		SerialAlgorithm algorithm(1);
		matrix H = smallH();
		matrix r = smallR();

		checkClose("betta is the operator pairing over the previous Ahh",
			111.0, algorithm.calcBetta(H, r, 12.0, -0.25, -0.5, 4.0, 3, 3), 0.0);
	}

	void testCalcAlphaIsTheNegatedResidualPairing()
	{
		SerialAlgorithm algorithm(1);
		matrix H = smallH();
		matrix r = smallR();

		checkClose("alpha is minus the residual pairing over Ahh",
			-8.75, algorithm.calcAlpha(r, H, 8.0, 3, 3), 0.0);
	}

	void testCalcHCombinesTheResidualAndThePreviousDirection()
	{
		SerialAlgorithm algorithm(1);
		matrix H = smallH();
		matrix r = smallR();
		algorithm.calcH(H, r, 2.0, 3, 3);

		checkClose("the new direction at the first interior node", -3.0, H[1][1], 0.0);
		checkClose("the new direction at the second interior node", -2.0, H[1][2], 0.0);
		checkClose("the new direction at the third interior node", -1.0, H[2][1], 0.0);
		checkClose("the new direction at the fourth interior node", 0.0, H[2][2], 0.0);
		checkClose("calcH leaves the boundary untouched", 0.0, H[0][1], 0.0);
	}

	void testCalcDiscrepancyAddsTheRightSide()
	{
		SerialAlgorithm algorithm(1);
		SolverParameters parameters = makeParameters(3, 3, 1e-7, 1000, 1);
		double h = parameters.h();
		double k = parameters.k();
		double A = 12.0;

		matrix V;
		V.assign(4, std::vector<double>(4));
		matrix r;
		r.assign(4, std::vector<double>(4, 99.0));

		algorithm.calcDiscrepancy(r, V, A, -0.25, -0.5, parameters.a, parameters.c, h, k, 3, 3);

		checkClose("an empty grid leaves only the right side",
			RightSide(parameters.a + h, parameters.c + k), r[1][1], 0.0);
		checkClose("calcDiscrepancy leaves the boundary untouched", 99.0, r[0][0], 0.0);
		checkClose("calcDiscrepancy leaves the far boundary untouched", 99.0, r[3][3], 0.0);
	}

	void testBothImplementationsComputeTheSameFormulas()
	{
		SerialAlgorithm serial(4);
		ParallelAlgorithm parallel(4);

		const size_t n = 31, m = 23;
		matrix H = filled(m + 1, n + 1, 0.3);
		matrix r = filled(m + 1, n + 1, 1.7);
		matrix V = filled(m + 1, n + 1, 2.9);
		double A = 12.0, param_x = -0.25, param_y = -0.5;

		check("both implementations apply the same difference operator",
			serial.calcAh(H, A, param_x, param_y, n, m) == parallel.calcAh(H, A, param_x, param_y, n, m));

		checkClose("both implementations compute the same scalar product",
			serial.scalarProduct(H, r, n, m), parallel.scalarProduct(H, r, n, m), 1e-9);

		checkClose("both implementations compute the same Ahh",
			serial.calcAhh(H, A, param_x, param_y, n, m),
			parallel.calcAhh(H, A, param_x, param_y, n, m), 1e-9);

		checkClose("both implementations compute the same betta",
			serial.calcBetta(H, r, A, param_x, param_y, 3.5, n, m),
			parallel.calcBetta(H, r, A, param_x, param_y, 3.5, n, m), 1e-9);

		checkClose("both implementations compute the same alpha",
			serial.calcAlpha(r, H, 3.5, n, m), parallel.calcAlpha(r, H, 3.5, n, m), 1e-9);

		matrix serialH = H;
		matrix parallelH = H;
		serial.calcH(serialH, r, 2.0, n, m);
		parallel.calcH(parallelH, r, 2.0, n, m);
		check("both implementations build the same direction", serialH == parallelH);

		SolverParameters parameters = makeParameters(n, m, 1e-7, 1000, 4);
		matrix serialR = r;
		matrix parallelR = r;
		serial.calcDiscrepancy(serialR, V, A, param_x, param_y, parameters.a, parameters.c,
			parameters.h(), parameters.k(), n, m);
		parallel.calcDiscrepancy(parallelR, V, A, param_x, param_y, parameters.a, parameters.c,
			parameters.h(), parameters.k(), n, m);
		check("both implementations build the same residual", serialR == parallelR);
	}

	void testBordersComeFromTheBoundaryFunctions()
	{
		SolverParameters parameters = makeParameters(8, 8, 1e-7, 1000, 1);
		matrix V;
		V.assign(parameters.m + 1, std::vector<double>(parameters.n + 1));
		SetBorders(V, parameters.h(), parameters.k(), parameters.a, parameters.c, parameters.n, parameters.m);

		checkClose("the left edge comes from mu1",
			mu1(parameters.c + 3 * parameters.k()), V[3][0], 0.0);
		checkClose("the right edge comes from mu2",
			mu2(parameters.c + 3 * parameters.k()), V[3][parameters.n], 0.0);
		checkClose("the bottom edge comes from mu3",
			mu3(parameters.a + 2 * parameters.h()), V[0][2], 0.0);
		checkClose("the top edge comes from mu4",
			mu4(parameters.a + 2 * parameters.h()), V[parameters.m][2], 0.0);
		checkClose("interior nodes start at zero", 0.0, V[3][3], 0.0);
	}

	void testChebyshevNormaTakesTheLargestAbsoluteValue()
	{
		matrix values = { { 1.0, -4.5, 2.0 }, { 0.0, 3.0, -2.5 } };
		checkClose("the Chebyshev norm is the largest absolute value",
			4.5, ChebyshevNorma(values), 0.0);

		matrix zero = { { 0.0, 0.0 }, { 0.0, 0.0 } };
		checkClose("the Chebyshev norm of a zero matrix is zero",
			0.0, ChebyshevNorma(zero), 0.0);
	}

	void testErrorIsTheLargestDeviationFromTheExactSolution()
	{
		SolverParameters parameters = makeParameters(4, 4, 1e-7, 1000, 1);
		double h = parameters.h();
		double k = parameters.k();

		matrix V;
		V.assign(parameters.m + 1, std::vector<double>(parameters.n + 1));
		for (size_t j = 0; j <= parameters.m; j++) {
			for (size_t i = 0; i <= parameters.n; i++) {
				V[j][i] = ExactSolution(parameters.a + i * h, parameters.c + j * k);
			}
		}

		checkClose("the exact solution has no error",
			0.0, calcError(V, h, k, parameters.a, parameters.c), 1e-15);

		V[2][2] += 0.25;
		checkClose("the error is the largest deviation",
			0.25, calcError(V, h, k, parameters.a, parameters.c), 1e-12);
	}

	void testSlaeAccuracyScalesTheResidualNorm()
	{
		SolverParameters parameters = makeParameters(10, 10, 1e-7, 1000, 1);
		double h = parameters.h();
		double k = parameters.k();
		double lambdaMin = getLambdaMin(h, k, parameters.n, parameters.m);

		check("the smallest eigenvalue is positive", lambdaMin > 0.0);

		double expected = 0.5 * std::sqrt(double((parameters.n - 1) * (parameters.m - 1))) / lambdaMin;
		checkClose("the SLAE accuracy scales the residual norm",
			expected, getSLAEAccuracySolution(0.5, h, k, parameters.n, parameters.m), 1e-12);
	}

	void testTheSolverReachesTheRequestedAccuracy()
	{
		SolverParameters parameters = makeParameters(20, 20, 1e-7, 20000, 1);
		SilentProgress silent;
		SolverResult result = SolveSerial(parameters, silent);

		check("the solver stops before the step limit",
			result.stepCount < parameters.maxSteps, describe(parameters.maxSteps, result.stepCount));
		check("the solver reaches the requested accuracy",
			result.accuracy <= parameters.eps, describe(parameters.eps, result.accuracy));
		check("the residual norm is small", result.discMax < 1e-4, describe(1e-4, result.discMax));
		check("the error against the exact solution is small",
			result.error < 1e-2, describe(1e-2, result.error));
	}

	void testTheSolverNeedsNoMoreStepsThanBefore()
	{
		SilentProgress silent;

		SolverResult square = SolveSerial(makeParameters(20, 20, 1e-7, 20000, 1), silent);
		check("a 20 by 20 grid still takes between 25 and 45 steps",
			square.stepCount >= 25 && square.stepCount <= 45, describe(34, square.stepCount));

		SolverResult oblong = SolveSerial(makeParameters(25, 15, 1e-7, 20000, 1), silent);
		check("a 25 by 15 grid still takes between 30 and 55 steps",
			oblong.stepCount >= 30 && oblong.stepCount <= 55, describe(42, oblong.stepCount));

		SolverResult large = SolveSerial(makeParameters(40, 40, 1e-7, 20000, 1), silent);
		check("a 40 by 40 grid still takes between 50 and 85 steps",
			large.stepCount >= 50 && large.stepCount <= 85, describe(67, large.stepCount));
	}

	void testTheSolverKeepsTheBoundary()
	{
		SolverParameters parameters = makeParameters(20, 20, 1e-7, 20000, 1);
		SilentProgress silent;
		SolverResult result = SolveSerial(parameters, silent);

		checkClose("the solver leaves the left edge untouched",
			mu1(parameters.c + 7 * parameters.k()), result.V[7][0], 0.0);
		checkClose("the solver leaves the right edge untouched",
			mu2(parameters.c + 7 * parameters.k()), result.V[7][parameters.n], 0.0);
		checkClose("the solver leaves the bottom edge untouched",
			mu3(parameters.a + 5 * parameters.h()), result.V[0][5], 0.0);
		checkClose("the solver leaves the top edge untouched",
			mu4(parameters.a + 5 * parameters.h()), result.V[parameters.m][5], 0.0);
	}

	void testTheReportedErrorMatchesTheGrid()
	{
		SolverParameters parameters = makeParameters(20, 20, 1e-7, 20000, 1);
		SilentProgress silent;
		SolverResult result = SolveSerial(parameters, silent);

		double h = parameters.h();
		double k = parameters.k();
		double worst = 0;
		for (size_t j = 0; j <= parameters.m; j++) {
			for (size_t i = 0; i <= parameters.n; i++) {
				double deviation = std::abs(result.V[j][i] - ExactSolution(parameters.a + i * h, parameters.c + j * k));
				if (deviation > worst) {
					worst = deviation;
				}
			}
		}

		checkClose("the reported error is the largest deviation on the grid",
			worst, result.error, 0.0);
	}

	void testAFinerGridGivesASmallerError()
	{
		SilentProgress silent;
		double coarse = SolveSerial(makeParameters(20, 20, 1e-9, 20000, 1), silent).error;
		double fine = SolveSerial(makeParameters(40, 40, 1e-9, 20000, 1), silent).error;

		check("a finer grid gives a smaller error", fine < coarse, describe(coarse, fine));
	}

	void testTheStepLimitStopsTheSolver()
	{
		SolverParameters parameters = makeParameters(20, 20, 1e-12, 5, 1);
		SilentProgress silent;

		SolverResult serial = SolveSerial(parameters, silent);
		check("the step limit stops the serial solver",
			serial.stepCount == parameters.maxSteps, describe(parameters.maxSteps, serial.stepCount));

		SolverResult parallel = SolveParallel(parameters, silent);
		check("the step limit stops the parallel solver",
			parallel.stepCount == parameters.maxSteps, describe(parameters.maxSteps, parallel.stepCount));
	}

	void testAnExactSolutionStopsTheSolver()
	{
		SolverParameters parameters = makeParameters(12, 12, 0.0, 20000, 1);
		SilentProgress silent;

		SolverResult serial = SolveSerial(parameters, silent);
		check("a 12 by 12 grid is solved exactly", serial.exactSolution);
		check("the solver stops long before the step limit",
			serial.stepCount < 40, describe(40, serial.stepCount));
		check("the exact solution beats the residual threshold",
			serial.discMax < BETHA, describe(BETHA, serial.discMax));

		SolverResult parallel = SolveParallel(parameters, silent);
		check("the parallel solver also stops on the exact solution", parallel.exactSolution);
	}

	void testProgressIsReportedOncePerStep()
	{
		SolverParameters parameters = makeParameters(20, 20, 1e-7, 20000, 1);
		RecordingProgress progress;
		SolverResult result = SolveSerial(parameters, progress);

		check("progress is reported once per step",
			int(progress.steps.size()) == result.stepCount,
			describe(result.stepCount, int(progress.steps.size())));

		bool ascending = true;
		for (size_t i = 0; i < progress.steps.size(); i++) {
			if (progress.steps[i] != int(i) + 1) {
				ascending = false;
			}
		}
		check("progress counts steps from one upwards", ascending);
	}

	void testBothAlgorithmsAgree()
	{
		const size_t threadCounts[] = { 1, 2, 4 };
		SilentProgress silent;

		for (size_t threads : threadCounts) {
			SolverParameters parameters = makeParameters(25, 15, 1e-7, 20000, threads);
			SolverResult serial = SolveSerial(parameters, silent);
			SolverResult parallel = SolveParallel(parameters, silent);

			std::string suffix = " on " + std::to_string(threads) + " threads";

			check("both algorithms take the same number of steps" + suffix,
				std::abs(serial.stepCount - parallel.stepCount) <= 2,
				describe(serial.stepCount, parallel.stepCount));
			check("both algorithms return the same grid" + suffix,
				largestDifference(serial.V, parallel.V) < 1e-9,
				describe(0.0, largestDifference(serial.V, parallel.V)));
			checkClose("both algorithms report the same error" + suffix,
				serial.error, parallel.error, 1e-9);
			checkClose("both algorithms report the same residual norm" + suffix,
				serial.discMax, parallel.discMax, 1e-9);

			if (threads == 1) {
				check("one thread reproduces the serial grid exactly" + suffix,
					serial.V == parallel.V);
				checkClose("one thread reproduces the serial accuracy exactly" + suffix,
					serial.accuracy, parallel.accuracy, 0.0);
			}
		}
	}

}

int main()
{
	testTheBoundaryFunctionsAgreeWithTheExactSolution();
	testTheRightSideIsTheLaplacianOfTheExactSolution();
	testTheSmallestEigenvalueApproachesTheContinuousOne();
	testTheDifferenceOperatorIsSymmetric();
	testTheDifferenceOperatorIsPositiveDefinite();
	testTheResidualOfTheExactSolutionIsSecondOrder();
	testTheSolverErrorIsSecondOrder();
	testScalarProductCoversTheInteriorOnly();
	testCalcAhAppliesTheDifferenceOperator();
	testCalcAhhIsTheOperatorAppliedToTheDirection();
	testCalcBettaDividesByThePreviousAhh();
	testCalcAlphaIsTheNegatedResidualPairing();
	testCalcHCombinesTheResidualAndThePreviousDirection();
	testCalcDiscrepancyAddsTheRightSide();
	testBothImplementationsComputeTheSameFormulas();
	testBordersComeFromTheBoundaryFunctions();
	testChebyshevNormaTakesTheLargestAbsoluteValue();
	testErrorIsTheLargestDeviationFromTheExactSolution();
	testSlaeAccuracyScalesTheResidualNorm();
	testTheSolverReachesTheRequestedAccuracy();
	testTheSolverNeedsNoMoreStepsThanBefore();
	testTheSolverKeepsTheBoundary();
	testTheReportedErrorMatchesTheGrid();
	testAFinerGridGivesASmallerError();
	testTheStepLimitStopsTheSolver();
	testAnExactSolutionStopsTheSolver();
	testProgressIsReportedOncePerStep();
	testBothAlgorithmsAgree();

	std::cout << "\n" << (checkCount - failureCount) << " of " << checkCount << " checks passed\n";
	return failureCount == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
