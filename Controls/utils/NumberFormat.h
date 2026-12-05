#pragma once

#include <cmath>

inline double RoundResult(double value)
{
	const int digits = 4;

	double exponent = std::round(std::log10(std::fabs(value)));
	double result = value * std::pow(10, -exponent);

	if (std::fabs(result) < 1.0) {
		result = result * 10.0;
		exponent -= 1;
	}
	else if (std::fabs(result) >= 10.0) {
		result = result / 10.0;
		exponent += 1;
	}

	result = std::round(result * std::pow(10, digits)) / std::pow(10, digits);
	return result * std::pow(10, exponent);
}
