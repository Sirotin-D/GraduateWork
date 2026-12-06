#pragma once

#include <vector>
#include <cmath>
#include <chrono>
#include <utility>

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

inline SolverResult SolveSerial(const SolverParameters& parameters, ProgressSink& progress) {
	const size_t n = parameters.n, m = parameters.m;
	const int a = parameters.a, b = parameters.b, c = parameters.c, d = parameters.d;
	const double h = parameters.h();
	const double k = parameters.k();
	const double param_x = -h * h;
	const double param_y = -k * k;
	const double A = -2 * (1 / param_x + 1 / param_y);

	matrix V, r, H, AH;
	V.assign(m + 1, vector<double>(n + 1));
	r.assign(m + 1, vector<double>(n + 1));
	H.assign(m + 1, vector<double>(n + 1));

	SetBorders(V, h, k, a, c, n, m);

	double Ahh = 0;
	int step_count = 0;
	double eps_curr = 0;
	double accuracy = 0;
	double v_old;
	double Disc_max = 0;
	bool ExactSol = false;

	auto start = chrono::steady_clock::now();
	do
	{
		r = calcDiscreapancy(r, V, param_x, param_y, A, a, b, c, d, n, m);
		Disc_max = ChebyshevNorma(r);
		if (Disc_max < BETHA) {
			ExactSol = true;
			break;
		}
		double betta = 0;
		if (step_count != 0) {
			betta = calcBetta(H, r, AH, A, param_x, param_y, Ahh, n, m);
		}
		H = calcH(H, r, betta, n, m);
		double alpha = calcAlpha(H, r, AH, param_x, param_y, A, Ahh, n, m);
		accuracy = 0;
		for (int j = 1; j < m; j++) {
			for (int i = 1; i < n; i++) {
				v_old = V[j][i];
				V[j][i] = v_old + alpha * H[j][i];
				eps_curr = abs(V[j][i] - v_old);
				if (eps_curr > accuracy) {
					accuracy = eps_curr;
				}
			}
		}

		step_count++;
		progress.Report(step_count);
	} while ((accuracy > parameters.eps) && (step_count < parameters.maxSteps));
	auto end = chrono::steady_clock::now();

	if (!ExactSol) {
		r = calcDiscreapancy(r, V, param_x, param_y, A, a, b, c, d, n, m);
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

inline SolverResult SolveParallel(const SolverParameters& parameters, ProgressSink& progress) {
	const size_t n = parameters.n, m = parameters.m;
	const int a = parameters.a, b = parameters.b, c = parameters.c, d = parameters.d;
	const size_t num_threads = parameters.threads;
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

	double alpha, Ahh = 0;
	int step_count = 0;
	double eps_curr = 0;
	double accuracy = 0;
	double Disc_max = 0;
	double v_old;
	bool ExactSol = false;

	auto start = chrono::steady_clock::now();
	do
	{
		r = parallelCalcDiscrepancy(r, V, param_x, param_y, A, a, b, c, d, n, m, num_threads);
		Disc_max = ChebyshevNorma(r);
		if (Disc_max < BETHA) {
			ExactSol = true;
			break;
		}
		matrix Ah;
		double betta = 0;
		if (step_count != 0) {
			Ah = parallelCalcAh(H, A, param_x, param_y, n, m, num_threads);
			betta = parallelScalarProduct(Ah, r, n, m, num_threads) / Ahh; // (Ah, r)
		}
		H = parallelCalcH(H, r, betta, n, m, num_threads);
		Ah = parallelCalcAh(H, A, param_x, param_y, n, m, num_threads);
		Ahh = parallelScalarProduct(Ah, H, n, m, num_threads); // (Ah, h)
		alpha = -parallelScalarProduct(r, H, n, m, num_threads) / Ahh; // (r, h)
		accuracy = 0;
		for (int j = 1; j < m; j++) {
			for (int i = 1; i < n; i++) {
				v_old = V[j][i];
				V[j][i] = v_old + alpha * H[j][i];
				eps_curr = abs(V[j][i] - v_old);
				if (eps_curr > accuracy) {
					accuracy = eps_curr;
				}
			}
		}

		step_count++;
		progress.Report(step_count);
	} while ((accuracy > parameters.eps) && (step_count < parameters.maxSteps));
	auto end = chrono::steady_clock::now();

	if (!ExactSol) {
		r = parallelCalcDiscrepancy(r, V, param_x, param_y, A, a, b, c, d, n, m, num_threads);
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
