#include "ConjugateGradients.h"
#include <time.h>
#include <fstream>
#include <sstream>
#define BETHA 1e-13

void setBorders(matrix& V, double h, double k, int a, int c, size_t n, size_t m) {
	for (int i = 0; i < m + 1; i++) {
		V[i][0] = test_mu1(c + i * k);
	}

	for (int i = 0; i < m + 1; i++) {
		V[i][n] = test_mu2(c + i * k);
	}

	for (int i = 0; i < n + 1; i++) {
		V[0][i] = test_mu3(a + i * h);
	}

	for (int i = 0; i < n + 1; i++) {
		V[m][i] = test_mu4(a + i * h);
	}

//	printMatrix(V);
}

double ÑhebyshevNorma(const matrix& matr) {
	double max = 0;
	for (int i = 1; i < matr.size()-1; i++) {
		for (int j = 1; j < matr[0].size()-1; j++) {
			if (abs(matr[i][j]) > max) {
				max = abs(matr[i][j]);
			}
		}
	}
	return max;
}

size_t countNumbersAfterComma(double value) {
	size_t count = 0;
	stringstream ss;
	return 0;
}

double _trim_tail(const double& p_value, const int p_decimal_places = 4, const int p_make_round = 1) {
	double exponent = round(log10(fabs(p_value)));

	double res = p_value * pow(10, -exponent);

	if (fabs(res) < 1.0) {
		res = res * 10.0;
		exponent -= 1;
	}
	else if (fabs(res) >= 10.0) {
		res = res / 10.0;
		exponent += 1;
	}

	if (p_make_round != 0) {
		res = round(res * pow(10, p_decimal_places)) / pow(10, p_decimal_places);
	}
	else {
		res = trunc(res * pow(10, p_decimal_places)) / pow(10, p_decimal_places);
	}

	res = res * pow(10, exponent);
	return res;
}

int main() {

	cout << "Enter x dimension: \n";
	size_t n;
	cin >> n;
	cout << "Enter y dimension: \n";
	size_t m;
	cin >> m;

	int a = -1, b = 1, c = -1, d = 1;

	double h = (b - a) / (double)n;
	double k = (d - c) / (double)m;
	cout << "h = " << h << endl;
	cout << "k = " << k << endl;

	double param_x = -h * h;
	double param_y = -k * k;
	cout << "param_x = " << param_x << endl;
	cout << "param_y = " << param_y << endl;
	double A = -2 * (1 / param_x + 1 / param_y);
	cout << "A = " << A << endl;

	matrix V, r, H, Ah;
	V.assign(m + 1, vector<double>(n + 1));
	r.assign(m + 1, vector<double>(n + 1));
	H.assign(m + 1, vector<double>(n + 1));
	
	setBorders(V, h, k, a, c, n, m);
	cout << "V:\n";
	printMatrix(V);
	double alpha, Ahh = 1;
	int step_count = 0;
	int max_step = 50;
	double eps = 0.00000001;
	double eps_curr = 0;
	double accuracy = 0;
	double v_old;
	double Disc_max = 0;
	bool ExactSol = false;
	double runtime = clock();
	
	do
	{
		
		r = calcDiscreapancy(r, V, param_x, param_y, A, a, b, c, d, n, m);
		cout << "r[" << step_count << "]:\n";
		printMatrix(r);
		Disc_max = ÑhebyshevNorma(r);
		if (Disc_max < BETHA) {
			ExactSol = true;
			break;
		}
		alpha = calcAlpha(H, r, param_x, param_y, A, Ahh, step_count, n, m);
		cout << "alpha[" << step_count << "] = " << alpha << endl;
		accuracy = 0;
		for (int i = 1; i < m; i++) {
			for (int j = 1; j < n; j++) {
				v_old = V[i][j];
				V[i][j] = v_old + alpha * H[i][j];
				eps_curr = abs(V[i][j] - v_old);
				if (eps_curr > accuracy) {
					accuracy = eps_curr;
				}
			}
		}
		
		step_count++;
		cout << "Accuracy[" << step_count << "] = " << accuracy << endl;
		cout << "V[" << step_count << "]\n";
		printMatrix(V);
	} while ((accuracy > eps) && (step_count < max_step) && accuracy > 1e-14);


	/*	do
	{
		accuracy = 0;
		r = calcDiscreapancy(r, V, param_x, param_y, A, a, b, c, d, n, m);
		double temp = 0, betta = 0, alpha = 0;
		betta = calcBetta(H, r, Ah, A, param_x, param_y, Ahh, n, m, temp);
		H = calcH(H, r, betta, n, m);
		alpha = calcAlpha(H, r, Ah, param_x, param_y, A, Ahh, n, m, temp);

		for (int i = 1; i < m; i++) {
			for (int j = 1; j < n; j++) {
				v_old = V[i][j];
				V[i][j] = v_old + alpha * H[i][j];
				eps_curr = abs(V[i][j] - v_old);
				if (eps_curr > accuracy) {
					accuracy = eps_curr;
				}
			}
		}
		step_count++;
	} while ((accuracy > eps) && (step_count < max_step));*/

	runtime = (clock() - runtime) / CLOCKS_PER_SEC;
	if (ExactSol) {
		cout << "Exact solution was found\n";
	}
	else
	{
		r = calcDiscreapancy(r, V, param_x, param_y, A, a, b, c, d, n, m);
		Disc_max = ÑhebyshevNorma(r);
	}
	cout << "Final r:\n";
	printMatrix(r);

	

	double error = calcError(V, h, k, a, c);
	double slaeAccuracySolution = getSLAEAccuracySolution(Disc_max, h, k, n, n);
	cout << "*************************************\n";
	cout << "Calculations completed\n";
	cout << "Number of iteration: " << step_count << endl;
	cout << "achieved accuracy: " << accuracy << endl;
	cout << "Modified Discrepancy: " << _trim_tail(Disc_max) << endl;
	cout << "Discrepancy: "  << Disc_max << endl;
	cout << "total error: " << error << endl;
	cout << "SLAE accuracy: " << slaeAccuracySolution << endl;
	cout << "lead time: " << runtime << endl;
	printMatrix(V);


	/*
	double v_new;
	static_cast <double>(a);
	static_cast <double>(b);
	static_cast <double>(c);
	static_cast <double>(d);
	
	ofstream outfile("out.txt");
	for (int i = 0; i < m + 1; i++)
		for (int j = 0; j < n + 1; j++) {
			v_new = V[i][j];
			double p = a + i * h;
			double e = c + j * k;
			outfile << p << "\t" << e << "\t" << v_new << "\n";
		}
		system("python show_results.py");

*/
/*
	cout << "Old Algorythm\n";
	double alpha_2, Ahh_2 = 1;
	int step_count_2 = 0;
	double eps_curr_2 = 0;
	double accuracy_2 = 0;
	double v_old_2;
	double runtime_2 = clock();

	matrix V_2, r_2, H_2;
	V_2.assign(m + 1, vector<double>(n + 1));
	r_2.assign(m, vector<double>(n));
	H_2.assign(m, vector<double>(n));
	
	setBorders(V_2, h, k, a, c, n, m);

	do
	{
		accuracy_2 = 0;
		r_2 = OldCalcDiscreapancy(r_2, V_2, param_x, param_y, A, a, b, c, d, n, m);
		alpha_2 = OldCalcAplpha(H_2, r_2, param_x, param_y, A, Ahh_2, n, m);
		for (int i = 1; i < m; i++) {
			for (int j = 1; j < n; j++) {
				v_old_2 = V_2[i][j];
				V_2[i][j] = v_old_2 + alpha_2 * H[i-1][j-1];
				eps_curr_2 = abs(V_2[i][j] - v_old_2);
				if (eps_curr_2 > accuracy_2) {
					accuracy_2 = eps_curr_2;
				}
			}
		}

		step_count_2++;
	} while ((accuracy_2 > eps) && (step_count_2 < max_step));
	runtime_2 = (clock() - runtime_2) / CLOCKS_PER_SEC;

	// calc final discreapancy
	r_2 = OldCalcDiscreapancy(r_2, V_2, param_x, param_y, A, a, b, c, d, n, m);

	double Disc_max_2 = 0;
	for (int i = 0; i < r_2.size(); i++) {
		for (int j = 0; j < r_2[0].size(); j++) {
			if (r_2[i][j] > Disc_max_2) {
				Disc_max_2 = r_2[i][j];
			}
		}
	}

	double error_2 = calcError(V_2, h, k, a, c);
	cout << "*************************************\n";
	cout << "Calculations completed\n";
	cout << "Total iterations: " << step_count_2 << endl;
	cout << "Achieved accuracy: " << accuracy_2 << endl;
	cout << "Error: " << error_2 << endl;
	cout << "Discreapancy: " << Disc_max_2 << endl;
	cout << "lead time: " << runtime_2 << endl;
	printMatrix(V_2);



	cout << "*************************************************\n";


	matrix PV, Pr, PH;
	PV.assign(m + 1, vector<double>(n + 1));
	Pr.assign(m, vector<double>(n));
	PH.assign(m, vector<double>(n));

	for (int i = 0; i < m + 1; i++) {
		PV[i][0] = test_mu1(c + i * k);
	}

	for (int i = 0; i < m + 1; i++) {
		PV[i][n] = test_mu2(c + i * k);
	}

	for (int i = 0; i < n + 1; i++) {
		PV[0][i] = test_mu3(a + i * h);
	}

	for (int i = 0; i < n + 1; i++) {
		PV[m][i] = test_mu4(a + i * h);
	}


	//	printMatrix(PV);

	double Palpha, PAhh = 1;
	int Pstep_count = 0;
	int Pmax_step = 1000;
	double Peps = 0.00000001;
	double Peps_curr = 0;
	double Paccuracy = 0;
	double Pv_old;
	int num_threads = 2;
	double parallelruntime = omp_get_wtime();
	do
	{
		Paccuracy = 0;
		Pr = parallelCalcDiscrepancy(Pr, PV, param_x, param_y, A, a, b, c, d, n, m, num_threads);

		//		Palpha = parallelCalcAlpha(PH, Pr, param_x, param_y, A, PAhh, n, m);
		Palpha = parallelCalcAlpha(PH, Pr, param_x, param_y, A, PAhh, n, m, num_threads);
		//		cout << "alpha[" << step_count << "] = " << alpha << endl;

		for (int i = 1; i < m; i++) {
			for (int j = 1; j < n; j++) {
				Pv_old = PV[i][j];
				PV[i][j] = Pv_old + Palpha * PH[i - 1][j - 1];
				Peps_curr = abs(PV[i][j] - Pv_old);
				if (Peps_curr > Paccuracy) {
					Paccuracy = Peps_curr;
				}
			}
		}

		Pstep_count++;
	} while ((Paccuracy > Peps) && (Pstep_count < Pmax_step));
	parallelruntime = omp_get_wtime() - parallelruntime;
	// calc final discreapancy
	Pr = parallelCalcDiscrepancy(Pr, PV, param_x, param_y, A, a, b, c, d, n, m, num_threads);

	double PDisc_max = 0;
	for (int i = 0; i < r.size(); i++) {
		for (int j = 0; j < r[0].size(); j++) {
			if (Pr[i][j] > PDisc_max) {
				PDisc_max = Pr[i][j];
			}
		}
	}

	double Perror = calcError(PV, h, k, a, c);
	//	printMatrix(PV);
	cout << endl;
	cout << "Parallel calculations completed\n";
	cout << "Total iterations: " << Pstep_count << endl;
	cout << "Achieved accuracy: " << Paccuracy << endl;
	cout << "Error: " << Perror << endl;
	cout << "Discreapancy: " << PDisc_max << endl;
	cout << "Lead time : " << parallelruntime << endl;
	/*
		for (int i = 0; i < V.size(); i++) {
			for (int j = 0; j < V[0].size(); j++) {
				if (!is_equal(V[i][j], PV[i][j])) {
					cout << "Sooka oni ne ravni" << endl;
					cout << "Uzel : (" << i << "," << j << ")\n";
					break;
				}
			}
		}
		matrix diff;
		diff.assign(m + 1, vector<double>(n + 1));

		for (int i = 0; i < V.size(); i++) {
			for (int j = 0; j < V[0].size(); j++) {
				diff[i][j] = V[i][j] - PV[i][j];
			}
		}

		printMatrix(diff);
	*/



	return 0;

	
}