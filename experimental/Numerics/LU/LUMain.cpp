#include <cstdlib>
#include <iostream>
#include <cmath>
#include "omp.h"
#define BLOCK_SIZE 32

void initializeMatrixA(double *A, std::size_t size) {
    for (std::size_t i = 0; i < size; i++) {
        for (std::size_t j = 0; j < size; j++) {
            A[i + j * size] = j + i;
        }
    }
    int diagCount = 0;
    double sum = 0;
    for (std::size_t i = 0; i < size; i++)
    {
        for (std::size_t j = 0; j < size; j++)
        {
            sum += std::abs(A[i + j * size]);
        }
        sum -= std::abs(A[i + diagCount * size]);
        A[i + diagCount * size] = sum + ((rand() % 5) + 1);
        ++diagCount;
        sum = 0;
    }
}

void DiagonalMatrixDecomposition(std::size_t offset, std::size_t size, std::size_t N, double* A, double* L, double* U) {
    size_t j;
#pragma omp parallel for schedule(static) private (j) collapse(2)
    for (size_t i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            U[N * (offset + i) + offset + j] = A[N * (offset + i) + offset + j];
        }
    }

    for (size_t i = 0; i < size; i++) {
        L[N * (offset + i) + offset + i] = 1;
#pragma omp parallel for schedule(static) private (j)
        for (size_t k = i + 1; k < size; k++) {
            double mu = U[N * (offset + k) + offset + i] / U[N * (offset + i) + offset + i];

            for (j = i; j < size; j++) {
                U[N * (offset + k) + offset + j] -= mu * U[N * (offset + i) + offset + j];
            }

            L[N * (offset + k) + offset + i] = mu;
            L[N * (offset + i) + offset + k] = 0;
        }
    }
#pragma omp parallel  for  private (j) collapse(2)
    for (size_t i = 1; i < size; i++) {
        for (j = 0; j < i; j++) {
            U[N * (offset + i) + offset + j] = 0;
        }
    }
}

void SolveUpperMatrix(std::size_t offset, std::size_t size, std::size_t N, double* A, double* L, double* U) {
    std::size_t rowNum;
    std::size_t colNum;
#pragma omp parallel for private(rowNum, colNum)
    for (std::size_t k = 0; k < N - offset - BLOCK_SIZE; k++) {
        rowNum = offset * N;
        colNum = offset + BLOCK_SIZE;

        U[rowNum + colNum + k] = A[rowNum + colNum + k];

        for (std::size_t i = 1; i < size; i++) {
            U[rowNum + i * N + colNum + k] = A[rowNum + i * N + colNum + k];

            for (std::size_t j = 0; j < i; j++) {
                U[rowNum + i * N + colNum + k] -= L[rowNum + i * N + j + offset] * U[rowNum + j * N + colNum + k];
            }
        }
    }
}

void SolveLowerMatrix(std::size_t offset, std::size_t size, std::size_t N, double* A, double* L, double* U) {
    std::size_t rowNum;
    std::size_t colNum;

#pragma omp parallel for private(rowNum, colNum)
    for (std::size_t k = 0; k < N - offset - BLOCK_SIZE; k++) {
        rowNum = (offset + BLOCK_SIZE + k) * N;
        colNum = offset;

        L[rowNum + colNum] = A[rowNum + colNum] / U[offset * N + colNum];

        for (std::size_t i = 1; i < size; i++) {
            L[rowNum + colNum + i] = A[rowNum + colNum + i];

            for (std::size_t j = 0; j < i; j++) {
                L[rowNum + colNum + i] -= L[rowNum + j + offset] * U[(offset + j) * N + colNum + i];
            }

            L[rowNum + colNum + i] /= U[(offset + i) * N + colNum + i];
        }
    }
}


void UpdateDiagonalSubMatrix(std::size_t offset, std::size_t size, std::size_t N, double* A, double* L, double* U) {
    std::size_t rowOffset;
#pragma omp parallel for if (N - offset > 400) private(rowOffset)
    for (std::size_t i = 0; i < N - offset - BLOCK_SIZE; i++) {

        rowOffset = (offset + BLOCK_SIZE + i) * N;

        for (std::size_t j = 0; j < N - offset - BLOCK_SIZE; j++) {
            double sum = 0;

            for (std::size_t k = 0; k < BLOCK_SIZE; k++) {
                sum += L[rowOffset + k + offset] * U[(offset + k) * N + offset + BLOCK_SIZE + j];
            }

            A[rowOffset + offset + BLOCK_SIZE + j] -= sum;
        }
    }
}


void LU_Decomposition(double* A, double* L, double* U, int n) {
    for (std::size_t offset = 0; offset < n; offset += BLOCK_SIZE) {
        if (n - offset <= BLOCK_SIZE) {
            DiagonalMatrixDecomposition(offset, n - offset, n, A, L, U);
            break;
        }

        DiagonalMatrixDecomposition(offset, BLOCK_SIZE, n, A, L, U);

#pragma omp parallel sections
        {
#pragma omp section
            {
                SolveUpperMatrix(offset, BLOCK_SIZE, n, A, L, U);
            }
#pragma omp section
            {
                SolveLowerMatrix(offset, BLOCK_SIZE, n, A, L, U);
            }
        }
        UpdateDiagonalSubMatrix(offset, BLOCK_SIZE, n, A, L, U);
    }
}

int validateSolution(const double *A, const double *L, const double *U, const int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0;
            for (int k = 0; k < n; k++) {
                sum += L[k + i * n] * U[j + k * n];
            }
            if (fabs(A[i*n + j] - sum) > 0.01) {
                std::cout << "Wrong solution\n";
                return -1;
            }
        }
    }
    return 0;
}

int runSingleLUTest(int n, int numThreads) {
    std::cout << "Num of threads = " << numThreads << std::endl;
    std::cout << "Block size = " << BLOCK_SIZE << std::endl;
    std::cout << "Matrix size = " << n << std::endl;
    omp_set_num_threads(numThreads);
    double *A = new double[n * n];
    double *ASource = new double[n * n];
    double *L = new double[n * n]{0};
    double *U = new double[n * n]{0};
    initializeMatrixA(A, n);
    memcpy((double *) ASource, (double *) A, sizeof(double) * n * n);
    double runtime = omp_get_wtime();
    LU_Decomposition(A, L, U, n);
    runtime = omp_get_wtime() - runtime;
    if (validateSolution(ASource, L, U, n) == -1) {
        return -1;
    }
    std::cout << "Current algorithm runtime: " << runtime << std::endl;
    delete[] L;
    delete[] U;
    delete[] A;
    delete[] ASource;
    return 0;
}

void validateLUTest() {
    std::cout << "Validate LU Test\n";
    int n = 10;
    int numThreads = 4;
    while (n <= 500) {
        if (runSingleLUTest(n, numThreads) == -1) {
            std::cout << "Test FAILED\n";
            return;
        }
        n+=10;
    }
}

void runLUTestWithDifferentNumThreads(int numThreads) {
    std::cout << "Run test with num of threads: " << numThreads << std::endl;
    int n = 1000;
    omp_set_num_threads(numThreads);
    while (n <= 3000) {
        std::cout << "Current matrix size = " << n << std::endl;
        double *A = new double[n * n];
        double *ASource = new double[n * n];
        double *L = new double[n * n]{0};
        double *U = new double[n * n]{0};
        initializeMatrixA(A, n);
        memcpy((double *) ASource, (double *) A, sizeof(double) * n * n);
        double runtime = omp_get_wtime();
        LU_Decomposition(A, L, U, n);
        runtime = omp_get_wtime() - runtime;
        if (validateSolution(ASource, L, U, n) == -1) {
            return;
        }
        std::cout << "Current algorithm runtime: " << runtime << std::endl;
        delete[] L;
        delete[] U;
        delete[] A;
        delete[] ASource;
        n+= 1000;
    }
}

void multiThreadingLUTest() {
    int numThreads = 1;
    while(numThreads <= 6) {
        runLUTestWithDifferentNumThreads(numThreads);
        numThreads++;
    }
}

int main() {
    srand(1);
    validateLUTest();
    return 0;
}