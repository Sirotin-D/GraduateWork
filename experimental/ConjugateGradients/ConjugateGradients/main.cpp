#include "Matrix.h"


//Точное решение для тестовой задачи
double U(double _x, double _y) {
	return exp(1 - pow(_x, 2) - pow(_y, 2));
}

// f - лапласиан со знаком "-"
double Laplas(double _x, double _y) {
	return 4 * (1 - pow(_x, 2) - pow(_y, 2)) * exp(1 - pow(_x, 2) - pow(_y, 2));
}


int main() {

	//Граничные условия Задачи
	double a = -1, b = 1;
	double c = -1, d = 1;
	int n, m;
	cout << "Enter n: ";
	cin >> n;
	cout << "Enter m: ";
	cin >> m;
	double h = (b - a) / n;
	double k = (d - c) / m;
	TMatrix<double> V, R, F; //Решение задачи, невязка и значение функции в правой части соответственно
	TVector<double> xBorder, yBorder; //Границы по оси x и y соответственно
	TMatrix<double> H;

	double eps = 0.00000001;
	int Nmax = 20000;

	double hE = -1 / pow(h, 2);
	double kE = -1 / pow(k, 2);
	double A = -2 * (hE + kE);

	V = TMatrix<double>(m + 1);
	for (int j = 0; j <= m; j++)
		V[j] = TVector<double>(n + 1);
	R = V;
	F = V;

	double x, y = c + k;
	for (int j = 1; j < m; j++)
	{
		x = a + h;
		for (int i = 1; i < n; i++)
		{
			F[j][i] = Laplas(x, y);
			x += h;
		}
		y += k;
	}

	x, y = c;
	for (int j = 0; j <= m; j++)
	{
		V[j][0] = U(a, y);
		V[j][n] = U(b, y);
		y += k;
	}
	x = a + h;
	for (int i = 1; i < n; i++)
	{
		V[0][i] = U(x, c);
		V[m][i] = U(x, d);
		x += h;
	}

	double q = 0;
	double Ahh = 1;
	double bet = 0;
	H = TMatrix<double>(m + 1);
	for (int j = 0; j <= m; j++) {
		H[j] = TVector<double>(n + 1);
	}
		
	TMatrix<double> u(m + 1);

	x, y = c;
	for (int j = 0; j <= m; j++)
	{
		u[j] = TVector<double>(n + 1);
		x = q;
		for (int i = 0; i <= n; i++)
		{
			u[j][i] = U(x, y);
			x += h;
		}
		y += k;
	}

	double accurancy = 0; //Погрешность решения и точость метода соответственно
	int IterationsCount = 0; //Количество итераций

	while ((accurancy > eps) && (IterationsCount < Nmax))
	{
		double temp;
		bet = 0;
		for (int j = 1; j < m; j++)
			for (int i = 1; i < n; i++)
			{
				R[j][i] = A * V[j][i] + hE * (V[j][i + 1] + V[j][i - 1]) + kE * (V[j + 1][i] + V[j - 1][i]) + F[j][i];
				bet += fabs(R[j][i]);
			}

		accurancy = 0;
		double z = 0;
		temp = 0;
		double res = 0;

		for (int j = 1; j < m; j++)
			for (int i = 1; i < n; i++)
			{
				res = A * H[j][i] + hE * (H[j][i + 1] + H[j][i - 1]) + kE * (H[j + 1][i] + H[j - 1][i]);
				temp += res * R[j][i];
			}

		z = temp / Ahh;

		H = R * (-1) + H * z;

		Ahh = 0; temp = 0;
		for (int j = 1; j < m; j++)
			for (int i = 1; i < n; i++)
			{
				res = A * H[j][i] + hE * (H[j][i + 1] + H[j][i - 1]) + kE * (H[j + 1][i] + H[j - 1][i]);
				temp += R[j][i] * H[j][i];
				Ahh += res * H[j][i];
			}
		q = -temp / Ahh;


		for (int j = 1; j < m; j++)
			for (int i = 1; i < n; i++)
			{
				temp = V[j][i];
				//
				V[j][i] = V[j][i] + q * H[j][i];
				//
				temp = fabs(V[j][i] - temp);
				if (temp > accurancy)
					accurancy = temp;
			}



		IterationsCount++;
	}


	
	
	double sup; //Переменная-помощник
	double error = 0; //Погрешность
	int ix = 0, jy = 0;
	for (int j = 0; j <= m; j++) {
		for (int i = 0; i <= n; i++)
		{
			sup = fabs(V[j][i] - u[j][i]);
			if (sup > error)
			{
				error = sup;
				ix = i;
				jy = j;
			}
		}
	}
		
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++) {
			R[j][i] = A * V[j][i] + hE * (V[j][i - 1] + V[j][i + 1]) + kE * (V[j - 1][i] + V[j + 1][i]) + F[j][i];
		}
	}


	double x_x = a + h * ix; // Значение x в самой плохой точке
	double y_y = c + k * jy; // Значение x в самой плохой точке

	double Nevyazkainf = 0;
	double ttemp;
	for (int j = 1; j < m; j++) {
		for (int i = 1; i < n; i++)
		{
			ttemp = fabs(R[j][i]);
			if (ttemp > Nevyazkainf)
				Nevyazkainf = ttemp;
		}
	}
		
	cout << "******************************************" << endl;
	cout << "Results of Conjugate Gradients: " << endl;
	cout << "Count of steps: " << IterationsCount << endl;
	cout << "Accurancy: " << accurancy << endl;
	cout << "Most negative point: (" << x_x << "," << y_y << ")" << endl;
	cout << "Nevyazka inf: " << Nevyazkainf << endl;



	return 0;
}