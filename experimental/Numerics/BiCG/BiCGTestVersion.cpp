//#pragma GCC optimize("O2")
#include <iostream>
#include <random>
#include "omp.h"
#include "CRSMatrix.h"
static auto validateValue = 0.01;

CRSMatrix generateRandomCRSMatrix(const int size)
{
    CRSMatrix result = {size,
                        size,
                        size * size,
                        std::vector<double>(size * size),
                        std::vector<int>(size * size),
                        std::vector<int>(size + 1)};

    std::random_device randomDevice;
    std::mt19937 mersenneTwister(randomDevice());
    std::uniform_real_distribution<> distribution(-5.0, 5.0);

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            result.val[i * size + j] = distribution(mersenneTwister);
            result.colIndex[i * size + j] = j;
        }
        result.rowPtr[i + 1] = result.rowPtr[i] + size;
    }
    return result;
}

double *generateVector(const int size)
{
    auto result = new double[size];
    std::random_device randomDevice;
    std::mt19937 mersenneTwister(randomDevice());
    std::uniform_real_distribution<> distribution(-10.0, 10.0);

    for (int i = 0; i < size; i++)
    {
        result[i] = distribution(mersenneTwister);
    }
    return result;
}

double getEuclideanCRSMatrixNorm(const CRSMatrix &matrix)
{
    double result = 0.0;
    for (int i = 0; i < matrix.nz; i++)
    {
        result += matrix.val[i] * matrix.val[i];
    }
    return sqrt(result);
}


double getEuclideanVectorNorm(const double *vec, const int size)
{
    double result = 0.0;
    for (int i = 0; i < size; i++)
    {
        result += vec[i] * vec[i];
    }
    return sqrt(result);
}

double getChebyshevVectorNorm(const double *vec, const int size) {
    double max = 0.0;
    for (int i = 0; i < size; i++) {
        auto moduleVal = std::abs(vec[i]);
        if (moduleVal > max) {
            max = moduleVal;
        }
    }
    return max;
}

double getChebyshevCRSMatrixNorm(const CRSMatrix &matrix) {
    double max = 0;
    for (int i = 0; i < matrix.nz; i++) {
        auto moduleVal = std::abs(matrix.val[i]);
        if (moduleVal > max) {
            max = moduleVal;
        }
    }
    return max;
}

void matrixMultVector(const CRSMatrix &matrix, const double *vector, double *res) {
    std::fill(res, res + matrix.n, 0.0);
#pragma omp parallel for
    for (int i = 0; i < matrix.n; i++)
    {
        res[i] = 0.0;
        for (int j = matrix.rowPtr[i]; j < matrix.rowPtr[i + 1]; j++)
            res[i] += matrix.val[j] * vector[matrix.colIndex[j]];
    }
}

double scalarVecMult(const double *vec1, const double *vec2, const int size) {
    auto result = 0.0;
#pragma omp parallel for reduction(+ : result)
    for (int i = 0; i < size; i++)
    {
        result += vec1[i] * vec2[i];
    }
    return result;
}

void vecSumWithCoeff(const double *vec1, const double *vec2, double *res, const double coeff, const int size) {
#pragma omp parallel for
    for (int i = 0; i < size; i++)
    {
        res[i] = vec1[i] + coeff * vec2[i];
    }
}

void vecDiff(const double *vec1, const double *vec2, double *res, const int size) {
#pragma omp parallel for
    for (int i = 0; i < size; i++)
    {
        res[i] = vec1[i] - vec2[i];
    }
}

void vecDiffWithCoeff(const double *vec1, const double *vec2, double *res, const double coeff, const int size) {
#pragma omp parallel for
    for (int i = 0; i < size; i++)
    {
        res[i] = vec1[i] - coeff * vec2[i];
    }
}

double getSolutionError(const double *x1, const double *x2, const int size) {
    auto result = 0.0;
#pragma omp parallel for reduction(+ : result)
    for (int i = 0; i < size; i++)
    {
        result += (x1[i] - x2[i]) * ((x1[i] - x2[i]));
    }
    return sqrt(result);
}

void transposeCRSMatrix(const CRSMatrix &matrix, CRSMatrix &resMatrix) {
    std::vector<std::vector<int>> iVec(matrix.n);
    std::vector<std::vector<double>> dVec(matrix.n);
    for (int i = 0; i < matrix.n; i++)
    {
        for (int j = matrix.rowPtr[i]; j < matrix.rowPtr[i + 1]; j++)
        {
            iVec[matrix.colIndex[j]].push_back(i);
            dVec[matrix.colIndex[j]].push_back(matrix.val[j]);
        }
    }
    int i = 0;
    for (int j = 0; j < matrix.n; j++)
    {
        for (int k = 0; k < iVec[j].size(); k++)
        {
            resMatrix.val[i] = dVec[j][k];
            resMatrix.colIndex[i] = iVec[j][k];
            i++;
        }
        resMatrix.rowPtr[j + 1] = resMatrix.rowPtr[j] + iVec[j].size();
    }
}

void SLE_Solver_CRS_BICG(CRSMatrix &A, double *b, double eps, int max_iter, double *x, int &count) {
    auto size = A.n;
    std::fill(x, x + size, 0.0);
    count = 0;
    auto p = new double[size]{0},
            p_ = new double[size]{0},
            Ap = new double[size]{0},
            xNext = new double[size]{0},
            discr = new double[size]{0},
            discr_ = new double[size]{0},
            discrNext = new double[size]{0},
            discrNext_ = new double[size]{0};

    std::copy(b, b + size, discr);
    std::copy(b, b + size, discr_);
    std::copy(b, b + size, p);
    std::copy(b, b + size, p_);
    CRSMatrix ATransposed =
            {A.n, A.n,
             A.nz,
             std::vector<double>(A.nz),
             std::vector<int>(A.nz),
             std::vector<int>(A.n + 1)
            };
    transposeCRSMatrix(A, ATransposed);

    do {
        count++;

        matrixMultVector(A, p, Ap);
        auto alpha = scalarVecMult(discr, discr_, size) / scalarVecMult(Ap, p_, size);
        vecSumWithCoeff(x, p, xNext, alpha, size);
        vecDiffWithCoeff(discr, Ap, discrNext, alpha, size);
        matrixMultVector(ATransposed, p_, Ap);
        vecDiffWithCoeff(discr_, Ap, discrNext_, alpha, size);
        auto beta = scalarVecMult(discrNext, discrNext_, size) / scalarVecMult(discr, discr_, size);

        auto error = getSolutionError(x, xNext, size);
        if (error < eps || beta == 0.0) {
            std::copy(xNext, xNext + size, x);
            return;
        }

        vecSumWithCoeff(discrNext, p, p, beta, size);
        vecSumWithCoeff(discrNext_, p_, p_, beta, size);
        std::swap(discr, discrNext);
        std::swap(discr_, discrNext_);
        std::copy(xNext, xNext + size, x);

    } while (count < max_iter);

    delete[] p;
    delete[] p_;
    delete[] Ap;
    delete[] xNext;
    delete[] discr;
    delete[] discr_;
    delete[] discrNext;
    delete[] discrNext_;
}

bool validateSolution(CRSMatrix &A, double *x, double *b, int n) {
    auto *Ax = new double[n]{};
    auto *upEq = new double[n]{};
    matrixMultVector(A, x, Ax);
    vecDiff(Ax, b, upEq, n);
    auto chebyshevNorm = getChebyshevVectorNorm(upEq, n) / getChebyshevCRSMatrixNorm(A);
    std::cout << "Chebyshev norm = " << chebyshevNorm << std::endl;
    delete[] Ax;
    delete[] upEq;
    if (chebyshevNorm > validateValue) {
        std::cout << "WRONG BiCG algorithm\n";
        return false;
    }
    return true;
}

double runSingleBiCG(CRSMatrix &matrix, double* b, int size, int maxIter, double eps, int numThreads) {
    omp_set_num_threads(numThreads);
    std::cout <<"Solution vector size: " << size << std::endl;
    std::cout << "Num of threads = " << numThreads << std::endl;
    auto x = new double[size]{};
    int count{0};

    auto runtime = omp_get_wtime();
    SLE_Solver_CRS_BICG(matrix, b, eps, maxIter, x, count);
    runtime = omp_get_wtime() - runtime;
    std::cout << "Runtime: " << runtime << std::endl;
    std::cout << "Iterations: " << count << std::endl;
    auto isSolutionValidated = validateSolution(matrix, x, b, size);
    delete[] x;

    if (!isSolutionValidated) {
        std::cout << "WRONG BiCG algorithm\n";
        return -1.0;
    }
    std::cout << "Current algorithm runtime: " << runtime << std::endl;
    return runtime;
}

double runSingleBiCGWithoutValidateSolution(CRSMatrix &matrix, double* b, int size, int maxIter, double eps, int numThreads) {
    omp_set_num_threads(numThreads);
    std::cout << "--------------------\n";
    std::cout << "Solution vector size: " << size << std::endl;
    std::cout << "Num of threads = " << numThreads << std::endl;
    auto x = new double[size]{};
    int count{0};

    auto runtime = omp_get_wtime();
    SLE_Solver_CRS_BICG(matrix, b, eps, maxIter, x, count);
    runtime = omp_get_wtime() - runtime;
    std::cout << "Runtime: " << runtime << std::endl;
    std::cout << "Iterations: " << count << std::endl;
    return runtime;
}

void validateBiCGTest() {
    std::cout << "Validate BiCG Test\n";
    int n{20};
    int numThreads{2};
    int  maxIter{100000};
    double eps{1e-9};
    while (n <= 200) {
        CRSMatrix matrix = generateRandomCRSMatrix(n);
        double *b = generateVector(n);
        if (runSingleBiCG(matrix, b, n, maxIter, eps, numThreads) == -1.0) {
            printTestFailed();
            return;
        }
        n+=10;
    }
    printTestPassed();
}

void multiThreadingBiCGTest() {
    std::cout << "Validate multithreading BiCG Test\n";
    int n{300};
    int  maxIter{100000};
    double eps{1e-3};
    while (n <= 500) {
        int numThreads{1};
        CRSMatrix matrix = generateRandomCRSMatrix(n);
        double *b = generateVector(n);
        auto singleBiCGRuntime = runSingleBiCGWithoutValidateSolution(matrix, b, n, maxIter, eps, numThreads);
        numThreads++;
        while (numThreads <= 12) {
            auto mutliThreadingBiCgRuntime = runSingleBiCGWithoutValidateSolution(matrix, b, n, maxIter, eps, numThreads);
            auto boost = singleBiCGRuntime / mutliThreadingBiCgRuntime;
            std::cout << "Boost = " << boost << std::endl;
            numThreads ++;
        }
        std::cout << "------------------------------------------------------------\n";
        n+=100;
    }
    printTestPassed();
}

int main()
{
    validateBiCGTest();
    multiThreadingBiCGTest();
    return 0;
}