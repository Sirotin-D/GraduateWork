#pragma once
#include "GeneralFunctions.h"

class Algorithm
{
public:
	virtual ~Algorithm() = default;

	double calcBetta(const matrix& H, const matrix& r, double A, double param_x, double param_y,
		double Ahh, size_t n, size_t m) const
	{
		matrix Ah = calcAh(H, A, param_x, param_y, n, m);
		return scalarProduct(Ah, r, n, m) / Ahh;
	}

	double calcAhh(const matrix& H, double A, double param_x, double param_y,
		size_t n, size_t m) const
	{
		matrix Ah = calcAh(H, A, param_x, param_y, n, m);
		return scalarProduct(Ah, H, n, m);
	}

	double calcAlpha(const matrix& r, const matrix& H, double Ahh, size_t n, size_t m) const
	{
		return -scalarProduct(r, H, n, m) / Ahh;
	}

	virtual void calcDiscrepancy(matrix& r, const matrix& V, double A, double param_x, double param_y,
		int a, int c, double h, double k, size_t n, size_t m) const = 0;

	virtual matrix calcAh(const matrix& H, double A, double param_x, double param_y,
		size_t n, size_t m) const = 0;

	virtual void calcH(matrix& H, const matrix& r, double betta, size_t n, size_t m) const = 0;

	virtual double scalarProduct(const matrix& left, const matrix& right, size_t n, size_t m) const = 0;
};
