#pragma once

// The standard headers the core needs, pulled in ahead of the native block
// below. Including them inside it would compile their inline code as native
// too, while the rest of the program uses the same headers from managed code.
#include <fstream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <limits>
#include <omp.h>
#include <chrono>
#include <utility>

// The numerical core is native. It names no managed type, and compiling it to
// MSIL would leave its loops to the JIT rather than to the C++ optimiser --
// which is the one thing this program exists to measure. Everything the core
// needs is defined inside this block, so the algorithm headers are included
// here rather than above.
#pragma managed(push, off)

#include "SerialAlgorithm.h"
#include "ParallelAlgorithm.h"

/// <summary>
/// Lets a run say how far it has got without knowing what displays that.
/// Report is called on every iteration; how often that is worth acting on
/// depends on what the caller draws, so the caller is the one who decides.
/// </summary>
struct ProgressSink {
	virtual void Report(int step) = 0;
protected:
	~ProgressSink() = default;
};

/// <summary>
/// The problem as the input fields state it. The grid steps stay derived
/// instead of stored, so no caller can hand in a step that disagrees with
/// the number of divisions it came from.
/// </summary>
struct SolverParameters {
	size_t n = 0, m = 0;
	int a = -1, b = 1, c = -1, d = 1;
	int maxSteps = 0;
	double eps = 0;
	size_t threads = 1;   // the serial solver ignores this

	double h() const { return (b - a) / (double)n; }
	double k() const { return (d - c) / (double)m; }
};

/// <summary>
/// Everything a finished run has to say. The runtime covers the iteration
/// loop alone: the discrepancy taken afterwards is reporting, not solving.
/// </summary>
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

	double Ahh = 1;
	int step_count = 0;
	double eps_curr = 0;
	double accuracy = 0;
	double v_old;
	double Disc_max = 0;
	bool ExactSol = false;

	auto start = chrono::high_resolution_clock::now();
	do
	{
		r = calcDiscreapancy(r, V, param_x, param_y, A, a, b, c, d, n, m);
		Disc_max = ChebyshevNorma(r);
		if (Disc_max < BETHA) {
			ExactSol = true;
			break;
		}
		double betta = calcBetta(H, r, AH, A, param_x, param_y, Ahh, n, m);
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
	auto end = chrono::high_resolution_clock::now();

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

	double alpha, Ahh = 1;
	int step_count = 0;
	double eps_curr = 0;
	double accuracy = 0;
	double Disc_max = 0;
	double v_old;
	bool ExactSol = false;

	double parallelruntime = omp_get_wtime();
	do
	{
		r = parallelCalcDiscrepancy(r, V, param_x, param_y, A, a, b, c, d, n, m, num_threads);
		Disc_max = ChebyshevNorma(r);
		if (Disc_max < BETHA) {
			ExactSol = true;
			break;
		}
		alpha = parallelCalcAlpha(H, r, param_x, param_y, A, step_count, Ahh, n, m, num_threads);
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
	parallelruntime = omp_get_wtime() - parallelruntime;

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
	result.runtime = parallelruntime;
	result.exactSolution = ExactSol;
	return result;
}

#pragma managed(pop)
