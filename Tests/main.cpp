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
