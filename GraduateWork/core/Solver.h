#pragma once

#include <fstream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <limits>
#include <chrono>
#include <utility>

#pragma managed(push, off)

#include "SerialAlgorithm.h"
#include "ParallelAlgorithm.h"

struct ProgressSink {
	virtual void Report(int step) = 0;
protected:
	~ProgressSink() = default;
};

struct SolverParameters {
	size_t n = 0, m = 0;
	int a = -1, b = 1, c = -1, d = 1;
	int maxSteps = 0;
	double eps = 0;
	size_t threads = 1;

	double h() const { return (b - a) / (double)n; }
	double k() const { return (d - c) / (double)m; }
};

struct SolverResult {
	matrix V;
	int stepCount = 0;
	double accuracy = 0;
	double discMax = 0;
	double error = 0;
	double slaeAccuracy = 0;
	double runtime = 0;
	bool exactSolution = false;
};

inline SolverResult Solve(const Algorithm& algorithm, const SolverParameters& parameters, ProgressSink& progress) {
	const size_t n = parameters.n, m = parameters.m;
	const int a = parameters.a, c = parameters.c;
	const double h = parameters.h();
	const double k = parameters.k();
	const double param_x = -h * h;
	const double param_y = -k * k;
	const double A = -2 * (1 / param_x + 1 / param_y);

	matrix V, r, H;
	V.assign(m + 1, vector<double>(n + 1));
	r.assign(m + 1, vector<double>(n + 1));
	H.assign(m + 1, vector<double>(n + 1));

	SetBorders(V, h, k, a, c, n, m);

	double Ahh = 0;
	int step_count = 0;
	double accuracy = 0;
	double Disc_max = 0;
	bool ExactSol = false;

	auto start = chrono::high_resolution_clock::now();
	do
	{
		algorithm.calcDiscrepancy(r, V, A, param_x, param_y, a, c, h, k, n, m);
		Disc_max = ChebyshevNorma(r);
		if (Disc_max < BETHA) {
			ExactSol = true;
			break;
		}

		double betta = step_count == 0
			? 0.0
			: algorithm.calcBetta(H, r, A, param_x, param_y, Ahh, n, m);
		algorithm.calcH(H, r, betta, n, m);
		Ahh = algorithm.calcAhh(H, A, param_x, param_y, n, m);
		double alpha = algorithm.calcAlpha(r, H, Ahh, n, m);

		accuracy = 0;
		for (int j = 1; j < m; j++) {
			for (int i = 1; i < n; i++) {
				double v_old = V[j][i];
				V[j][i] = v_old + alpha * H[j][i];
				double eps_curr = abs(V[j][i] - v_old);
				if (eps_curr > accuracy) {
					accuracy = eps_curr;
				}
			}
		}

		step_count++;
		progress.Report(step_count);
	} while ((accuracy > parameters.eps) && (step_count < parameters.maxSteps));
	auto end = chrono::high_resolution_clock::now();

	if (!ExactSol) {
		algorithm.calcDiscrepancy(r, V, A, param_x, param_y, a, c, h, k, n, m);
		Disc_max = ChebyshevNorma(r);
	}

	SolverResult result;
	result.V = std::move(V);
	result.stepCount = step_count;
	result.accuracy = accuracy;
	result.discMax = Disc_max;
	result.error = calcError(result.V, h, k, a, c);
	result.slaeAccuracy = getSLAEAccuracySolution(Disc_max, h, k, n, m);
	result.runtime = chrono::duration<double>(end - start).count();
	result.exactSolution = ExactSol;
	return result;
}

inline SolverResult SolveSerial(const SolverParameters& parameters, ProgressSink& progress) {
	SerialAlgorithm algorithm(parameters.threads);
	return Solve(algorithm, parameters, progress);
}

inline SolverResult SolveParallel(const SolverParameters& parameters, ProgressSink& progress) {
	ParallelAlgorithm algorithm(parameters.threads);
	return Solve(algorithm, parameters, progress);
}

#pragma managed(pop)
