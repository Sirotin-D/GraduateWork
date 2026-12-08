//
// Created by Dmitry Sirotin on 09.05.2023.
//
#pragma once
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

static bool isPrintable = true;

void printMatrix(double *matrix, int size) {
    if (!isPrintable) {
        return;
    }
//for each row...
    for (int i = 0; i < size; i++) {
//for each column
        for (int j = 0; j < size; j++) {
//print out the cell
            cout << left << setw(9) << setprecision(3) << matrix[j + i * size] << left << setw(9);
        }
//new line when ever row is done
        cout << endl;
    }
}

void printMatrixValue(const double *matrix, const int size, const int row, const int col, const string& matrixName) {
    if (!isPrintable) {
        return;
    }
    cout << matrixName << "[" << row << "][" << col << "] = " << matrix[col + row*size] << endl;
}