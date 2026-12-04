#pragma once
#include "Algorithm.h"
#include <omp.h>

class ParallelAlgorithm : public Algorithm
{
public:
	explicit ParallelAlgorithm(size_t threads)
	{
		omp_set_num_threads((int)threads);
	}

	void calcDiscrepancy(matrix& r, const matrix& V, double A, double param_x, double param_y,
		int a, int c, double h, double k, size_t n, size_t m) const override
	{
		int i, j;
#pragma omp parallel for shared(r, V, A, param_x, param_y, h, k) private(i) schedule(static)
		for (j = 1; j < m; j++) {
			for (i = 1; i < n; i++) {
				r[j][i] = V[j][i] * A
					+ (V[j][i + 1] + V[j][i - 1]) / param_x
					+ (V[j + 1][i] + V[j - 1][i]) / param_y
					+ RightSide(a + i * h, c + j * k);
			}
		}
	}

	matrix calcAh(const matrix& H, double A, double param_x, double param_y,
		size_t n, size_t m) const override
	{
		matrix Ah;
		Ah.assign(m + 1, vector<double>(n + 1));
		int i, j;
#pragma omp parallel for shared(Ah, H, A, param_x, param_y) private(i) schedule(static)
		for (j = 1; j < m; j++) {
			for (i = 1; i < n; i++) {
				Ah[j][i] = A * H[j][i]
					+ (H[j][i - 1] + H[j][i + 1]) / param_x
					+ (H[j - 1][i] + H[j + 1][i]) / param_y;
			}
		}
		return Ah;
	}

	void calcH(matrix& H, const matrix& r, double betta, size_t n, size_t m) const override
	{
		int i, j;
#pragma omp parallel for shared(H, r, betta) private(i) schedule(static)
		for (j = 1; j < m; j++) {
			for (i = 1; i < n; i++) {
				H[j][i] = r[j][i] * (-1) + H[j][i] * betta;
			}
		}
	}

	double scalarProduct(const matrix& left, const matrix& right, size_t n, size_t m) const override
	{
		double sum = 0;
		int i, j;
#pragma omp parallel for shared(left, right) private(i) reduction(+:sum) schedule(static)
		for (j = 1; j < m; j++) {
			for (i = 1; i < n; i++) {
				sum += left[j][i] * right[j][i];
			}
		}
		return sum;
	}
};
