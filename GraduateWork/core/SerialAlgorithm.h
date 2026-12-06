#pragma once

#include "Algorithm.h"

class SerialAlgorithm : public Algorithm {
public:
	using Algorithm::Algorithm;

	void CalcDiscrepancy(matrix& r, const matrix& V) override;
	double ChebyshevNorm(const matrix& values) override;
	void CalcAh(matrix& Ah, const matrix& H) override;
	double ScalarProduct(const matrix& first, const matrix& second) override;
	void CalcH(matrix& H, const matrix& r, double betta) override;
	double UpdateSolution(matrix& V, const matrix& H, double alpha) override;
};
