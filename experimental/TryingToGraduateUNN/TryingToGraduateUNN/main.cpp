#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include <omp.h>
#include <thread>
#include "SerialAlgorithm.h"
using namespace std;







void printMatrix(vector<double> v) {
	size_t size = v.size();
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			cout << v[i * size + j] << " ";
		}
		cout << endl;
	}
}

void printM(vector<double> vec, int size) {
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			cout << setw(10) << vec[i * size + j] << "     ";;
		}
		cout << endl;
	}
}
// size = n+1
void newSetBorders(vector<double> &V, size_t size, double h, double k, int a, int c) {
	for (int j = 0; j < size + 1; j++) {
		V[j * (size + 1)] = mu1(c + j * k);
	}

	for (int j = 0; j < size + 1; j++) {
		V[j * (size + 1) + size] = mu2(c + j * k);
	}

	for (int i = 0; i < size + 1; i++) {
		V[i] = mu3(a + i * h);
	}

	for (int i = 0; i < size + 1; i++) {
		V[size * (size + 1) + i] = mu4(a + i * h);
	}
}


void newCalcDiscr(vector<double>& r, vector<double> V, double param_x, double param_y, double A, int a, int b, int c, int d, size_t n, size_t num_threads) {
	double h = (b - a) / (double)n;
	double k = (d - c) / (double)n;
	int i, j;
	omp_set_num_threads(num_threads);
#pragma omp parallel for shared(param_x, param_y) private(i) 
	for ( j = 1; j < n; j++) {
		for ( i = 1; i < n; i++) {
			r[j * (n + 1) + i] = V[j * (n + 1) + i] * A + (V[j * (n + 1) + i + 1] + V[j * (n + 1) + (i - 1)]) / param_x +
				(V[(j + 1) * (n + 1) + i] + V[(j - 1) * (n + 1) + i]) / param_y + RightSide(a + i * h, c + j * k);
		}
	}
}

void newCalcAh(vector<double> H, vector<double> r, vector<double>& Ah, double A, double param_x, double param_y, size_t n, size_t num_threads) {
	int i, j;
	omp_set_num_threads(num_threads);
#pragma omp parallel for private(i)
	for ( j = 1; j < n; j++) {
		for ( i = 1; i < n; i++) {
			Ah[j * (n + 1) + i] = A * H[j * (n + 1) + i] + (H[j * (n + 1) + (i - 1)] + H[j * (n + 1) + (i + 1)]) / param_x + (H[(j - 1) * (n + 1) + i] + H[(j + 1) * (n + 1) + i]) / param_y;
		}
	}
}
// Îòëè÷àåòñÿ íà 1å-16
double newCalcAhh(vector<double> Ah, vector<double> r, size_t n, size_t num_threads) {
	double temp = 0;
	int i, j;
	omp_set_num_threads(num_threads);
#pragma omp parallel for shared(Ah, r) private(i) reduction(+:temp) 
	for ( j = 1; j < n; j++) {
		for ( i = 1; i < n; i++) {
			temp += Ah[j * (n + 1) + i]*r[j * (n + 1) + i];
		}
	}
	return temp;
}


void newCalcH(vector<double>& H, vector<double> r, double betta, size_t n, size_t num_threads) {
	int i, j;
	omp_set_num_threads(num_threads);
#pragma omp parallel for shared(betta) private(i)
	for ( j = 1; j < n; j++) {
		for ( i = 1; i < n; i++) {
			H[j * (n + 1) + i] = r[j * (n + 1) + i] * (-1) + H[j * (n + 1) + i] * betta;
		}
	}
}

double newCalcAlpha(vector<double>& H, vector<double>& r, double param_x, double param_y, double A, double& Ahh, size_t n, size_t num_threads) {
	//Ïåðâûé ýòàï
	double temp = 0, betta = 0, alpha = 0;


	vector<double> Ah((n + 1) * (n + 1));
	newCalcAh(H, r, Ah, A, param_x, param_y, n, num_threads);
//	cout << "Ah:\n";
//	printM(Ah, n+1);
	temp = newCalcAhh(Ah, r, n, num_threads);
//	cout << " Temp = Ahh = " << temp << endl;
	betta = temp / Ahh;


//	cout << "Betta = temp / Ahh = " << betta << endl;
	newCalcH(H, r, betta, n, num_threads);
//	cout << "H:\n";
//	printM(H, n + 1);




	Ahh = 0; temp = 0;
	newCalcAh(H, r, Ah, A, param_x, param_y, n, num_threads);
//	cout << "Ah:\n";
//	printM(Ah, n + 1);
	Ahh = newCalcAhh(Ah, H, n, num_threads);
//	cout << "Ahh = " << Ahh << endl;

	temp = newCalcAhh(r, H, n, num_threads);
	alpha = -temp / Ahh;
//	cout << "Alpha = " << alpha << endl;


	return alpha;
}

double newÑhebyshevNorma(vector<double> r, size_t n) {
	double temp = 0;
	for (int j = 1; j < n; j++) {
		for (int i = 1; i < n; i++) {
			if (temp < abs(r[j * (n + 1) + i])) {
				temp = abs(r[j * (n + 1) + i]);
			}
		}
	}
	return temp;
}

double newCalcError(vector<double> V, double h, double k, int a, int c, int n) {
	double error = 0, max_error = 0;
	for (int j = 0; j < (n + 1); j++) {
		for (int i = 0; i < (n + 1); i++) {
			error = abs(V[j * (n + 1) + i] - ExactSolution(a + i * h, c + j * k));
			if (error > max_error) {
				max_error = error;
			}
		}
	}
	return max_error;
}

int main() {
		
	int a = -1, b = 1, c = -1, d = 1;

	size_t n;
	cout << "Enter n: \n";
	cin >> n;
	double h = (b - a) / (double)n;
	double k = (d - c) / (double)n;
	double param_x = -h * h;
	double param_y = -k * k;
	double A = -2 * (1 / param_x + 1 / param_y);
//	cout << "h = " << h << endl;
//	cout << "k = " << k << endl;
//	cout << "param_x = " << param_x << endl;
//	cout << "param_y = " << param_y << endl;
//	cout << "A = " << A << endl;

	vector<double> V((n + 1)* (n + 1));
	vector<double> H((n + 1)* (n + 1));
	vector<double> r((n + 1)* (n + 1));


	newSetBorders(V, n, h, k, a, c);



//	printM(V, n+1);

	double alpha, Ahh = 1;
	int step_count = 0;
	int max_step = 2000;
	double eps = 0.00000001;
	double eps_curr = 0;
	double accuracy = 0;
	double v_old;
	size_t num_threads = 2;
	
	double parallelruntime = omp_get_wtime();
	double clocktime = clock();
	auto start = chrono::high_resolution_clock::now();
	do
	{
		accuracy = 0;
		newCalcDiscr(r, V, param_x, param_y, A, a, b, c, d, n, num_threads);
//		cout << "r[" << step_count << "]:\n";
//		printM(r, n+1);
		alpha = newCalcAlpha(H, r, param_x, param_y, A, Ahh, n, num_threads);
//		cout << "Alpha = " << alpha << endl;
		for (int j = 1; j < n; j++) {
			for (int i = 1; i < n; i++) {
				v_old = V[j * (n + 1) + i];
				V[j * (n + 1) + i] = v_old + alpha * H[j * (n + 1) + i];
				eps_curr = abs(V[j * (n + 1) + i] - v_old);
				if (eps_curr > accuracy) {
					accuracy = eps_curr;
				}
			}
		}
		step_count++;
//		cout << "V[" << step_count << "]:\n";
//		printM(V, n + 1);
	} while ((accuracy > eps) && (step_count < max_step));
	auto end = chrono::high_resolution_clock::now();
	parallelruntime = omp_get_wtime() - parallelruntime;
	chrono::duration<double> duration = end - start;
	
	clocktime = (double)(clock() - clocktime) / CLOCKS_PER_SEC;

	newCalcDiscr(r, V, param_x, param_y, A, a, b, c, d, n, num_threads);
//	cout << "Final r:\n";
//	printM(r, n + 1);
	double Disc_max = newÑhebyshevNorma(r, n);
	double error = newCalcError(V, h, k, a, c, n);
	double slaeAccuracySolution = getSLAEAccuracySolution(Disc_max, h, k, n, n);

	cout << "*************************************************\n";
	cout << "Calculations completed:\n";
	cout << "Number of iteration: " << step_count << endl;
	cout << "achieved accuracy: " << accuracy << endl;	
	cout << "Discrepancy: " << Disc_max << endl;
	cout << "total error: " << error << endl;
	cout << "SLAE accuracy: " << slaeAccuracySolution << endl;
	cout << "lead time: " << duration.count() << endl;
	cout << "omp_get_wtime() = " << parallelruntime << endl;
	cout << "clocktime() = " << clocktime << endl;
//	printM(V, n + 1);



	
	
	return 0;
}