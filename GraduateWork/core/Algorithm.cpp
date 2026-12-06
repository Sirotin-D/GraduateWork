#include "Algorithm.h"

SolverResult Algorithm::Solve(ProgressSink& progress) {
	matrix V, r, H, Ah;
	V.assign(m + 1, std::vector<double>(n + 1));
	r.assign(m + 1, std::vector<double>(n + 1));
	H.assign(m + 1, std::vector<double>(n + 1));
	Ah.assign(m + 1, std::vector<double>(n + 1));

	SetBorders(V, h, k, a, c, n, m);

	double Ahh = 0;
	int step_count = 0;
	double accuracy = 0;
	double Disc_max = 0;
	bool ExactSol = false;

	auto start = std::chrono::steady_clock::now();
	do
	{
		CalcDiscrepancy(r, V); // r^(s) = A v^(s) + RightSide
		Disc_max = ChebyshevNorm(r); // max |r^(s)|
		if (Disc_max < BETHA) {
			ExactSol = true;
			break;
		}
		double betta = 0;
		if (step_count != 0) {
			betta = ScalarProduct(Ah, r) / Ahh; // (Ah, r), Ah still holds A h^(s-1)
		}
		CalcH(H, r, betta); // h^(s) = betta * h^(s-1) - r^(s)
		CalcAh(Ah, H); // A h^(s)
		Ahh = ScalarProduct(Ah, H); // (Ah, h)
		double alpha = -ScalarProduct(r, H) / Ahh; // (r, h)
		accuracy = UpdateSolution(V, H, alpha); // v^(s+1) = v^(s) + alpha * h^(s)

		step_count++;
		progress.Report(step_count);
	} while ((accuracy > parameters.eps) && (step_count < parameters.maxSteps));
	auto end = std::chrono::steady_clock::now();

	if (!ExactSol) {
		CalcDiscrepancy(r, V); // r^(s) = A v^(s) + RightSide
		Disc_max = ChebyshevNorm(r); // max |r^(s)|
	}

	SolverResult result;
	result.V = std::move(V);
	result.stepCount = step_count;
	result.accuracy = accuracy;
	result.discMax = Disc_max;
	result.error = calcError(result.V, h, k, a, c);
	result.slaeAccuracy = getSLAEAccuracySolution(Disc_max, h, k, n, m);
	result.runtime = std::chrono::duration<double>(end - start).count();
	result.exactSolution = ExactSol;
	return result;
}
