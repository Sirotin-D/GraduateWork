#pragma once

#include <vector>
#include <cmath>
constexpr double PI = 3.141592653589793238462643383279502884197169399375105820974944;
constexpr auto BETHA = 1e-13;

using matrix = std::vector<std::vector<double>>;

inline double ExactSolution(double _x, double _y) {
	return std::exp(1 - std::pow(_x, 2) - std::pow(_y, 2));
}

inline double getLambdaMin(double h, double k, size_t n, size_t m) {
	return 4.0 / h / h * std::sin(PI / 2.0 / n) * std::sin(PI / 2.0 / n) + 4.0 / k / k * std::sin(PI / 2.0 / m) * std::sin(PI / 2.0 / m);
}

inline double mu1(double y)
{
	return std::exp(-std::pow(y, 2));
}

inline double mu2(double y)
{
	return std::exp(-std::pow(y, 2));

}

inline double mu3(double x)
{
	return std::exp(-std::pow(x, 2));
}

inline double mu4(double x)
{
	return std::exp(-std::pow(x, 2));
}

// Right side with sign "-"
inline double RightSide(double _x, double _y)
{
	return -4 * (1 - std::pow(_x, 2) - std::pow(_y, 2)) * std::exp(1 - std::pow(_x, 2) - std::pow(_y, 2));
}

void SetBorders(matrix& V, double h, double k, int a, int c, size_t n, size_t m);

double calcError(const matrix& V, double h, double k, int a, int c);

double getSLAEAccuracySolution(double Disc_max, double h, double k, size_t n, size_t m);
