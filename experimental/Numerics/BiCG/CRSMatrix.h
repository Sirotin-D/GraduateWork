//
// Created by Дмитрий on 26.05.2023.
//
#pragma once
#include <vector>
#include <iomanip>

struct CRSMatrix
{
    int n; // Число строк в матрице
    int m; // Число столбцов в матрице
    int nz; // Число ненулевых элементов в разреженной матрице
    std::vector<double> val; // Массив значений матрицы по строкам
    std::vector<int> colIndex; // Массив номеров столбцов
    std::vector<int> rowPtr; // Массив индексов начала строк
};


void printCRSMatrix(CRSMatrix &matrix) {
    for (int i = 0; i < matrix.n; i++)
    {
        for (int j = 0; j < matrix.n; j++)
        {
            std::cout << std::left << std::setw(9) << std::setprecision(3) << matrix.val[i * matrix.n + j] << std::left << std::setw(9);
        }
        printf("\n");
    }
}

void printVector(double *vec, int size) {
    for (int i = 0; i < size; i++)
    {
        std::cout << std::left << std::setw(9) << std::setprecision(3) << vec[i] << std::left << std::setw(9);
    }
    printf("\n");
}

void printTestPassed() {
    std::cout << "***************\n";
    std::cout << "**Test PASSED**\n";
    std::cout << "***************\n";
}

void printTestFailed() {
    std::cout << "***************\n";
    std::cout << "**Test FAILED**\n";
    std::cout << "***************\n";
}