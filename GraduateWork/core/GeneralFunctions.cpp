#include "GeneralFunctions.h"

void SetBorders(matrix& V, double h, double k, int a, int c, size_t n, size_t m) {

	for (int i = 0; i < m + 1; i++) {
		V[i][0] = mu1(c + i * k);
	}

	for (int i = 0; i < m + 1; i++) {
		V[i][n] = mu2(c + i * k);
	}

	for (int i = 0; i < n + 1; i++) {
		V[0][i] = mu3(a + i * h);
	}

	for (int i = 0; i < n + 1; i++) {
		V[m][i] = mu4(a + i * h);
	}

}

double calcError(const matrix& V, double h, double k, int a, int c) {
	double error = 0, max_error = 0;

	for (int i = 0; i < V.size(); i++) {
		for (int j = 0; j < V[0].size(); j++) {
			error = std::abs(V[i][j] - ExactSolution(a + j * h, c + i * k));
			if (error > max_error) {
				max_error = error;
			}
		}
	}

	return max_error;
}

double getSLAEAccuracySolution(double Disc_max, double h, double k, size_t n, size_t m) {
	double lambdamin = getLambdaMin(h, k, n, m);
	return Disc_max * std::sqrt((n - 1) * (m - 1)) / lambdamin;
}
