#pragma once

#include <vector>
#include <cmath>
#include <chrono>
#include <utility>

#include "GeneralFunctions.h"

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

class Algorithm {
public:
	explicit Algorithm(const SolverParameters& parameters)
		: parameters(parameters), n(parameters.n), m(parameters.m),
		a(parameters.a), b(parameters.b), c(parameters.c), d(parameters.d),
		h(parameters.h()), k(parameters.k()),
		param_x(-h * h), param_y(-k * k),
		A(-2 * (1 / param_x + 1 / param_y)) {
	}

	virtual ~Algorithm() = default;

	SolverResult Solve(ProgressSink& progress) {
		matrix V, r, H, Ah;
		V.assign(m + 1, vector<double>(n + 1));
		r.assign(m + 1, vector<double>(n + 1));
		H.assign(m + 1, vector<double>(n + 1));
		Ah.assign(m + 1, vector<double>(n + 1));

		SetBorders(V, h, k, a, c, n, m);

		double Ahh = 0;
		int step_count = 0;
		double accuracy = 0;
		double Disc_max = 0;
		bool ExactSol = false;

		auto start = chrono::steady_clock::now();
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
		auto end = chrono::steady_clock::now();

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
		result.runtime = chrono::duration<double>(end - start).count();
		result.exactSolution = ExactSol;
		return result;
	}

protected:
	virtual void CalcDiscrepancy(matrix& r, const matrix& V) = 0;
	virtual double ChebyshevNorm(const matrix& values) = 0;
	virtual void CalcAh(matrix& Ah, const matrix& H) = 0;
	virtual double ScalarProduct(const matrix& first, const matrix& second) = 0;
	virtual void CalcH(matrix& H, const matrix& r, double betta) = 0;
	virtual double UpdateSolution(matrix& V, const matrix& H, double alpha) = 0;

	SolverParameters parameters;
	size_t n, m;
	int a, b, c, d;
	double h, k;
	double param_x, param_y, A;
};
