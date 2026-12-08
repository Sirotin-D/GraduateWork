//
// Created by Sirotin Dmitry on 30.04.2022.
//

#include <vector>
#include <iomanip>
#include <iostream>
#include <cmath>
#ifndef UNTITLED_CONSTANTS_H
#define UNTITLED_CONSTANTS_H

using namespace std;

using vec3d = vector<vector<vector<double>>> ;
using matrix = vector<vector<double>>;

static double PI = 3.141592653589793238462643383279502884197169399375105820974944;
static constexpr double BETHA = 1e-10;

static double a = 0, b = 1, c = 0, d = 1;
static double T = 20.0;

static double theta = 16.67;
static double mu = 1.2;
static double thetazero = 1.128;
static double rho = 0.33;
static double GAMMA = 3.3;
static double omega = 0.023;
static double e = 1.67;
static double l = 16.67;
static double f = 9.0;

static double D_1 = 0.001;
static double D_2 = 1.0;
static double D_3 = 0.001;

//static double D_1 = 1.0;
//static double D_2 = 1.0;
//static double D_3 = 1.0;

static double getLambdaMin(double h_1, double h_2, size_t n_1, size_t n_2){
    return 4.0 / h_1 / h_1 * sin(PI / 2.0 / n_1) * sin(PI / 2.0 / n_1) + 4.0 / h_2 / h_2 * sin(PI / 2.0 / n_2) *
    sin(PI / 2.0 / n_2);
}

static double getSLAEAccuracySolution(double Disc_max, double h_1, double h_2, size_t n_1, size_t n_2){
    double lambdaMin = getLambdaMin(h_1, h_2, n_1, n_2);
    return Disc_max * sqrt((n_1-1)*(n_2-1))/lambdaMin;
}

static void printMatrix(matrix& V){
    cout << "Y\\X |";
    int p = 0;
    while (p < V[0].size()){
        cout << "   " << setw(13) << p << "|"; // 7
        p++;
    }
    cout << endl;
    for (int j = 0; j < V.size(); j++){
        if (j < 10){
            cout << j << "   |";
        }
        else{
            cout << j << "  |";
        }
        for (int i = 0; i < V[0].size(); i++){
            cout << "   " << setw(13) << V[j][i] << "|"; // 7
//            cout << "   " << setw(7) << ceil(V[j][i]*1000)/1000 << "|";
        }
        cout << endl;
    }
    cout << endl;
}



#endif //UNTITLED_CONSTANTS_H
