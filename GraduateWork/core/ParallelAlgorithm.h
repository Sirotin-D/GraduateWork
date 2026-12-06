#pragma once
#include "Algorithm.h"


void parallelCalcDiscrepancy(matrix& r, const matrix& V, double param_x, double param_y, double A, int a, int b, int c, int d, size_t n, size_t m, size_t threads) {
	double h = (b - a) / (double)n;
	double k = (d - c) / (double)m;
#pragma omp parallel for num_threads(threads) schedule(static)
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			r[j][i] = V[j][i] * A + (V[j][i + 1] + V[j][i - 1]) / param_x + (V[j + 1][i] + V[j - 1][i]) / param_y + RightSide(a + i * h, c + j * k);
		}
	}
}


double parallelChebyshevNorma(const matrix& matr, size_t threads) {
	double max = 0;
	int rows = (int)matr.size();
	int cols = (int)matr[0].size();
#pragma omp parallel num_threads(threads)
	{
		double local = 0;
#pragma omp for schedule(static) nowait
		for (int j = 0; j < rows; j++) {
			for (int i = 0; i < cols; i++) {
				if (abs(matr[j][i]) > local) {
					local = abs(matr[j][i]);
				}
			}
		}
#pragma omp critical
		if (local > max) {
			max = local;
		}
	}
	return max;
}


void parallelCalcAh(matrix& Ah, const matrix& H, double A, double param_x, double param_y, size_t n, size_t m, size_t threads) {
#pragma omp parallel for num_threads(threads) schedule(static)
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			Ah[j][i] = A * H[j][i] + (H[j][i - 1] + H[j][i + 1]) / param_x + (H[j - 1][i] + H[j + 1][i]) / param_y; // (A,h)
		}
	}
}


double parallelScalarProduct(const matrix& a, const matrix& b, size_t n, size_t m, size_t threads) {
	double temp = 0;
#pragma omp parallel for num_threads(threads) reduction(+:temp) schedule(static)
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			temp += a[j][i] * b[j][i];
		}
	}
	return temp;
}


void parallelCalcH(matrix& H, const matrix& r, double betta, size_t n, size_t m, size_t threads) {
#pragma omp parallel for num_threads(threads) schedule(static)
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			H[j][i] = r[j][i] * (-1) + H[j][i] * betta; // h^(s) = betta * h^(s-1) - r^(s)
		}
	}
}


double parallelUpdateSolution(matrix& V, const matrix& H, double alpha, size_t n, size_t m, size_t threads) {
	double accuracy = 0;
#pragma omp parallel num_threads(threads)
	{
		double local = 0;
#pragma omp for schedule(static) nowait
		for (int j = 1; j < m; j++) {
			for (int i = 1; i < n; i++) {
				double v_old = V[j][i];
				V[j][i] = v_old + alpha * H[j][i]; // v^(s+1) = v^(s) + alpha * h^(s)
				double eps_curr = abs(V[j][i] - v_old);
				if (eps_curr > local) {
					local = eps_curr;
				}
			}
		}
#pragma omp critical
		if (local > accuracy) {
			accuracy = local;
		}
	}
	return accuracy;
}


class ParallelAlgorithm : public Algorithm {
public:
	explicit ParallelAlgorithm(const SolverParameters& parameters)
		: Algorithm(parameters), threads(parameters.threads) {
	}

protected:
	void CalcDiscrepancy(matrix& r, const matrix& V) override {
		parallelCalcDiscrepancy(r, V, param_x, param_y, A, a, b, c, d, n, m, threads);
	}

	double ChebyshevNorm(const matrix& values) override {
		return parallelChebyshevNorma(values, threads);
	}

	void CalcAh(matrix& Ah, const matrix& H) override {
		parallelCalcAh(Ah, H, A, param_x, param_y, n, m, threads);
	}

	double ScalarProduct(const matrix& first, const matrix& second) override {
		return parallelScalarProduct(first, second, n, m, threads);
	}

	void CalcH(matrix& H, const matrix& r, double betta) override {
		parallelCalcH(H, r, betta, n, m, threads);
	}

	double UpdateSolution(matrix& V, const matrix& H, double alpha) override {
		return parallelUpdateSolution(V, H, alpha, n, m, threads);
	}

	size_t threads;
};
