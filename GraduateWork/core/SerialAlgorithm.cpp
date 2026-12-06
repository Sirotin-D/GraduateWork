#include "SerialAlgorithm.h"

void SerialAlgorithm::CalcDiscrepancy(matrix& r, const matrix& V) {
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			r[j][i] = V[j][i] * A + (V[j][i + 1] + V[j][i - 1]) / param_x + (V[j + 1][i] + V[j - 1][i]) / param_y + RightSide(a + i * h, c + j * k);
		}
	}
}

double SerialAlgorithm::ChebyshevNorm(const matrix& values) {
	double max = 0;
	for (int j = 0; j < values.size(); j++) {
		for (int i = 0; i < values[0].size(); i++) {
			if (std::abs(values[j][i]) > max) {
				max = std::abs(values[j][i]);
			}
		}
	}
	return max;
}

void SerialAlgorithm::CalcAh(matrix& Ah, const matrix& H) {
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			Ah[j][i] = A * H[j][i] + (H[j][i - 1] + H[j][i + 1]) / param_x + (H[j - 1][i] + H[j + 1][i]) / param_y; // (A,h)
		}
	}
}

double SerialAlgorithm::ScalarProduct(const matrix& first, const matrix& second) {
	double temp = 0;
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			temp += first[j][i] * second[j][i];
		}
	}
	return temp;
}

void SerialAlgorithm::CalcH(matrix& H, const matrix& r, double betta) {
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			H[j][i] = r[j][i] * (-1) + H[j][i] * betta; // h^(s) = betta * h^(s-1) - r^(s)
		}
	}
}

double SerialAlgorithm::UpdateSolution(matrix& V, const matrix& H, double alpha) {
	double accuracy = 0;
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			double v_old = V[j][i];
			V[j][i] = v_old + alpha * H[j][i]; // v^(s+1) = v^(s) + alpha * h^(s)
			double eps_curr = std::abs(V[j][i] - v_old);
			if (eps_curr > accuracy) {
				accuracy = eps_curr;
			}
		}
	}
	return accuracy;
}
