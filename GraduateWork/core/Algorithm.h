#pragma once

#include <vector>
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
		: parameters(parameters),
		n(parameters.n),
		m(parameters.m),
		a(parameters.a),
		b(parameters.b),
		c(parameters.c),
		d(parameters.d),
		h(parameters.h()),
		k(parameters.k()),
		param_x(-h * h),
		param_y(-k * k),
		A(-2 * (1 / param_x + 1 / param_y)) {
	}

	virtual ~Algorithm() = default;

	SolverResult Solve(ProgressSink& progress);

	virtual void CalcDiscrepancy(matrix& r, const matrix& V) = 0;
	virtual double ChebyshevNorm(const matrix& values) = 0;
	virtual void CalcAh(matrix& Ah, const matrix& H) = 0;
	virtual double ScalarProduct(const matrix& first, const matrix& second) = 0;
	virtual void CalcH(matrix& H, const matrix& r, double betta) = 0;
	virtual double UpdateSolution(matrix& V, const matrix& H, double alpha) = 0;

protected:
	SolverParameters parameters;
	size_t n, m;
	int a, b, c, d;
	double h, k;
	double param_x, param_y, A;
};
