#pragma once
#include <iostream>
#include <vector>
#include <iomanip>
#include <omp.h>
#include <cmath>
#include <limits>

#define PI 3.141592653589793238462643383279502884197169399375105820974944
#define watch(x) cout << x << endl;
using namespace std;

bool is_equal(double x, double y) {
	return fabs(x - y) < numeric_limits<double>::epsilon();
}

using matrix = vector<vector<double>>;

double ExactSolution(double _x, double _y) {
	return exp(1 - pow(_x, 2) - pow(_y, 2));
}
//borders
double test_mu1(double y)
{
	return exp(-pow(y, 2));
}

double test_mu2(double y)
{
	return exp(-pow(y, 2));

}

double test_mu3(double x)
{
	return exp(-pow(x, 2));
}

double test_mu4(double x)
{
	return exp(-pow(x, 2));
}

// Laplasian with sign "-"
double Laplas(double _x, double _y)
{
	return -4 * (1 - pow(_x, 2) - pow(_y, 2)) * exp(1 - pow(_x, 2) - pow(_y, 2));
}

double getLambdaMin(double h, double k, size_t n, size_t m) {
	return 4.0 / h / h * sin(PI / 2.0 / n) * sin(PI / 2.0 / n) + 4.0 / k / k * sin(PI / 2.0 / m) * sin(PI / 2.0 / m);
}

void printMatrix(const matrix &V) {
	for (int i = 0; i < V.size(); i++) {
		for (int j = 0; j < V[0].size(); j++) {
			cout << setw(10) << V[i][j] << "     ";
		}
		cout << endl;
	}
	cout << endl;
}

double getSLAEAccuracySolution(double Disc_max, double h, double k, size_t n, size_t m) {
	double lambdamin = getLambdaMin(h, k, n, m);
	return Disc_max * sqrt((n - 1) * (m - 1)) / lambdamin;
}


matrix calcDiscreapancy(matrix& r, const matrix& V, double param_x, double param_y, double A, int a, int b, int c, int d, size_t n, size_t m) {
	double h = (b - a) / (double)n;
	double k = (d - c) / (double)m;
	for (int i = 1; i < m; i++) {
		for (int j = 1; j < n; j++) {
			r[i][j] = V[i][j] * A + (V[i][j + 1] + V[i][j - 1]) / param_x + (V[i + 1][j] + V[i - 1][j]) / param_y + Laplas(a + j * h, c + i * k);
		}
	}
	return r;
}




matrix calcAh(matrix &H, matrix &r, double A, double param_x, double param_y, size_t n, size_t m) {
	matrix Ah;
	Ah.assign(m + 1, vector<double>(n + 1));
	for (int i = 1; i < m; i++) {
		for (int j = 1; j < n; j++) {
			Ah[i][j] = A * H[i][j] + (H[i][j-1] + H[i][j+1]) / param_x + (H[i+1][j] + H[i-1][j]) / param_y; 	
		}
	}
	return Ah;
}




double calcAhh(matrix& Ah, matrix& r, size_t n, size_t m) {
	double temp = 0;
	for (int i = 1; i < m; i++) {
		for (int j = 1; j < n; j++) {
			temp += Ah[i][j] * r[i][j];// (Ah,h)
		}
	}
	return temp;
}



matrix calcH(matrix& H, matrix&r, double betta, size_t n, size_t m) {
	for (int i = 1; i < m; i++) {
		for (int j = 1; j < n; j++) {
			H[i][j] = r[i][j] * (-1) + H[i][j] * betta; // h^(s) = betta * h^(s-1) - r^(s)
		}
	}
	return  H;
}

double calcBetta(matrix &H, matrix &r, matrix& Ah, double A, double param_x, double param_y, double &Ahh, size_t n, size_t m, double &temp) {

	
	Ah = calcAh(H, r, A, param_x, param_y, n, m);

	temp = calcAhh(Ah, r, n, m);
	double betta = temp / Ahh;

	return betta;
}

double calcAlpha(matrix& H, matrix& r, double param_x, double param_y, double A, double &Ahh, int step_count, size_t n, size_t m) {
	
	//Первый этап
	double temp = 0, betta = 0, alpha = 0;
	matrix Ah;
	if (step_count !=0 ) {
		Ah = calcAh(H, r, A, param_x, param_y, n, m);
		cout << "Ah:\n";
		printMatrix(Ah);
		temp = calcAhh(Ah, r, n, m);
		cout << " Temp = Ahh = " << temp << endl;
		betta = temp / Ahh;
		cout << "Betta = temp / Ahh = " << betta << endl;
	}
	
	//Второй этап
	H = calcH(H, r, betta, n, m);
	cout << "H:\n";
	printMatrix(H);
	//Третий этап
	
	
	Ahh = 0; temp = 0;

	Ah = calcAh(H, r, A, param_x, param_y, n, m);
	cout << "Ah:\n";
	printMatrix(Ah);
	Ahh = calcAhh(Ah, H, n, m);
	cout << "Ahh = " << Ahh << endl;

	temp = calcAhh(r, H, n, m);
	cout << " Temp = " << temp << endl;
	alpha = -temp / Ahh;
	cout << "Alpha = " << alpha << endl;
	return alpha;

}


/*
double calcAlpha(matrix& H, matrix& r, matrix& Ah, double param_x, double param_y, double A, double& Ahh, size_t n, size_t m, double temp) {

	//Третий этап
	Ahh = 0; temp = 0;

	Ah = calcAh(H, r, A, param_x, param_y, n, m);

	Ahh = calcAhh(Ah, H, n, m);


	temp = calcAhh(r, H, n, m);
	double alpha = -temp / Ahh;

	return alpha;

}
*/





double calcError(matrix V, double h, double k, int a, int c) {
	double error = 0, max_error = 0;

	for (int i = 0; i < V.size(); i++) {
		for (int j = 0; j < V[0].size(); j++) {
			error = abs(V[i][j] - ExactSolution(a + j * h, c + i * k));
			if (error > max_error) {
				max_error = error;
			}
		}
	}

	return max_error;
}