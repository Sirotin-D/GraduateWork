#include <iostream>
#include <random>
#include "omp.h"

struct CRSMatrix
{
    int n; // Число строк в матрице
    int m; // Число столбцов в матрице
    int nz; // Число ненулевых элементов в разреженной матрице
    std::vector<double> val; // Массив значений матрицы по строкам
    std::vector<int> colIndex; // Массив номеров столбцов
    std::vector<int> rowPtr; // Массив индексов начала строк
};

CRSMatrix generateRandomCRSMatrix(const int size) {
    CRSMatrix result = {size,
                        size,
                        size * size,
                        std::vector<double>(size * size),
                        std::vector<int>(size * size),
                        std::vector<int>(size + 1)};

    std::random_device randomDevice;
    std::mt19937 mersenneTwister(randomDevice());
    std::uniform_real_distribution<> distribution(-10.0, 10.0);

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

double *generateRandomVector(const int size) {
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

double getChebyshevVectorNorm(const double *vec, const int size) {
    auto max = 0.0;
    for (int i = 0; i < size; i++) {
        auto moduleVal = std::abs(vec[i]);
        if (moduleVal > max) {
            max = moduleVal;
        }
    }
    return max;
}

double getChebyshevCRSMatrixNorm(const CRSMatrix &matrix) {
    auto max = 0.0;
    for (int i = 0; i < matrix.nz; i++) {
        auto moduleValue = std::abs(matrix.val[i]);
        if (moduleValue > max) {
            max = moduleValue;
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

double getSolutionError(const double *xOld, const double *xNew, const int size) {
    auto result = 0.0;
#pragma omp parallel for reduction(+ : result)
    for (int i = 0; i < size; i++)
    {
        result += (xOld[i] - xNew[i]) * ((xOld[i] - xNew[i]));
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

int main() {
    const auto size{250};
    const auto maxIter{100000};
    const auto eps{1e-10};
    auto count{0};
    auto x = new double[size]{};
    const auto b = generateRandomVector(size);
    auto matrix = generateRandomCRSMatrix(size);

    auto runtime = omp_get_wtime();
    SLE_Solver_CRS_BICG(matrix, b, eps, maxIter, x, count);
    runtime = omp_get_wtime() - runtime;

    std::cout << "Runtime: " << runtime << std::endl;
    std::cout << "Iterations: " << count << std::endl;
    auto *Ax = new double[size]{0};
    auto *upEqualVec = new double[size]{0};
    matrixMultVector(matrix, x, Ax);
    vecDiff(Ax, b, upEqualVec, size);
    auto chebyshevNorm = getChebyshevVectorNorm(upEqualVec, size) / getChebyshevCRSMatrixNorm(matrix);
    std::cout << "Chebyshev norm = " << chebyshevNorm << std::endl;
    delete[] b;
    delete[] Ax;
    delete[] upEqualVec;
}