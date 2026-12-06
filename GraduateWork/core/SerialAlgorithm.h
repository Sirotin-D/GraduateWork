#pragma once
#include "Algorithm.h"




void calcDiscrepancy(matrix& r, const matrix& V, double param_x, double param_y, double A, int a, int b, int c, int d, size_t n, size_t m) {
	double h = (b - a) / (double)n;
	double k = (d - c) / (double)m;
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			r[j][i] = V[j][i] * A + (V[j][i + 1] + V[j][i - 1]) / param_x + (V[j + 1][i] + V[j - 1][i]) / param_y + RightSide(a + i * h, c + j * k);
		}
	}
}


double ChebyshevNorma(const matrix& matr) {
	double max = 0;
	for (int j = 0; j < matr.size(); j++) {
		for (int i = 0; i < matr[0].size(); i++) {
			if (abs(matr[j][i]) > max) {
				max = abs(matr[j][i]);
			}
		}
	}
	return max;
}


void calcAh(matrix& Ah, const matrix& H, double A, double param_x, double param_y, size_t n, size_t m) {
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			Ah[j][i] = A * H[j][i] + (H[j][i - 1] + H[j][i + 1]) / param_x + (H[j - 1][i] + H[j + 1][i]) / param_y; // (A,h)			
		}
	}
}

double scalarProduct(const matrix& a, const matrix& b, size_t n, size_t m) {
	double temp = 0;
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			temp += a[j][i] * b[j][i];
		}
	}
	return temp;
}


void calcH(matrix& H, const matrix& r, double betta, size_t n, size_t m) {
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			H[j][i] = r[j][i] * (-1) + H[j][i] * betta; // h^(s) = betta * h^(s-1) - r^(s)
		}
	}
}


double updateSolution(matrix& V, const matrix& H, double alpha, size_t n, size_t m) {
	double accuracy = 0;
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			double v_old = V[j][i];
			V[j][i] = v_old + alpha * H[j][i]; // v^(s+1) = v^(s) + alpha * h^(s)
			double eps_curr = abs(V[j][i] - v_old);
			if (eps_curr > accuracy) {
				accuracy = eps_curr;
			}
		}
	}
	return accuracy;
}


class SerialAlgorithm : public Algorithm {
public:
	using Algorithm::Algorithm;

protected:
	void CalcDiscrepancy(matrix& r, const matrix& V) override {
		calcDiscrepancy(r, V, param_x, param_y, A, a, b, c, d, n, m);
	}

	double ChebyshevNorm(const matrix& values) override {
		return ChebyshevNorma(values);
	}

	void CalcAh(matrix& Ah, const matrix& H) override {
		calcAh(Ah, H, A, param_x, param_y, n, m);
	}

	double ScalarProduct(const matrix& first, const matrix& second) override {
		return scalarProduct(first, second, n, m);
	}

	void CalcH(matrix& H, const matrix& r, double betta) override {
		calcH(H, r, betta, n, m);
	}

	double UpdateSolution(matrix& V, const matrix& H, double alpha) override {
		return updateSolution(V, H, alpha, n, m);
	}
};
