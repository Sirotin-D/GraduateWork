#include "ParallelAlgorithm.h"

void ParallelAlgorithm::CalcDiscrepancy(matrix& r, const matrix& V) {
#pragma omp parallel for num_threads(threads) schedule(static)
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			r[j][i] = V[j][i] * A + (V[j][i + 1] + V[j][i - 1]) / param_x + (V[j + 1][i] + V[j - 1][i]) / param_y + RightSide(a + i * h, c + j * k);
		}
	}
}

double ParallelAlgorithm::ChebyshevNorm(const matrix& values) {
	double max = 0;
	int rows = (int)values.size();
	int cols = (int)values[0].size();
#pragma omp parallel num_threads(threads)
	{
		double local = 0;
#pragma omp for schedule(static) nowait
		for (int j = 0; j < rows; j++) {
			for (int i = 0; i < cols; i++) {
				if (std::abs(values[j][i]) > local) {
					local = std::abs(values[j][i]);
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

void ParallelAlgorithm::CalcAh(matrix& Ah, const matrix& H) {
#pragma omp parallel for num_threads(threads) schedule(static)
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			Ah[j][i] = A * H[j][i] + (H[j][i - 1] + H[j][i + 1]) / param_x + (H[j - 1][i] + H[j + 1][i]) / param_y; // (A,h)
		}
	}
}

double ParallelAlgorithm::ScalarProduct(const matrix& first, const matrix& second) {
	double temp = 0;
#pragma omp parallel for num_threads(threads) reduction(+:temp) schedule(static)
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			temp += first[j][i] * second[j][i];
		}
	}
	return temp;
}

void ParallelAlgorithm::CalcH(matrix& H, const matrix& r, double betta) {
#pragma omp parallel for num_threads(threads) schedule(static)
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			H[j][i] = r[j][i] * (-1) + H[j][i] * betta; // h^(s) = betta * h^(s-1) - r^(s)
		}
	}
}

double ParallelAlgorithm::UpdateSolution(matrix& V, const matrix& H, double alpha) {
	double accuracy = 0;
#pragma omp parallel num_threads(threads)
	{
		double local = 0;
#pragma omp for schedule(static) nowait
		for (int j = 1; j < m; j++) {
			for (int i = 1; i < n; i++) {
				double v_old = V[j][i];
				V[j][i] = v_old + alpha * H[j][i]; // v^(s+1) = v^(s) + alpha * h^(s)
				double eps_curr = std::abs(V[j][i] - v_old);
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
