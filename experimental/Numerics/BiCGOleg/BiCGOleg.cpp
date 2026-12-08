#include <chrono>
#include <iostream>
#include <omp.h>
#include <random>

struct CRSMatrix
{
    int n;
    int m;
    int nz;
    std::vector<double> val;
    std::vector<int> colIndex;
    std::vector<int> rowPtr;
};

CRSMatrix generateCRSMatrix(int size)
{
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

double *generateVector(int size)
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

void denseMatrixPrint(CRSMatrix &matrix)
{
    for (int i = 0; i < matrix.n; i++)
    {
        for (int j = 0; j < matrix.n; j++)
        {
            printf("%2.3f ", matrix.val[i * matrix.n + j]);
        }
        printf("\n");
    }
}

void vectorPrint(double *x, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%2.3f ", x[i]);
    }
    printf("\n");
}

double crsMatrixNorm(CRSMatrix &A)
{
    double result = 0.0;
    for (int i = 0; i < A.nz; i++)
    {
        result += A.val[i] * A.val[i];
    }
    return sqrt(result);
}

void matmul(CRSMatrix &matrix, double *vector, double *res)
{
    std::fill(res, res + matrix.n, 0.0);
#pragma omp parallel for
    for (int i = 0; i < matrix.n; i++)
    {
        res[i] = 0.0;
        for (int j = matrix.rowPtr[i]; j < matrix.rowPtr[i + 1]; j++)
            res[i] += matrix.val[j] * vector[matrix.colIndex[j]];
    }
}

double dot(double *a, double *b, int size)
{
    double result = 0.0;
#pragma omp parallel for reduction(+ : result)
    for (int i = 0; i < size; i++)
    {
        result += a[i] * b[i];
    }
    return result;
}

void vecSum(double *a, double *b, double *x, int size)
{
#pragma omp parallel for
    for (int i = 0; i < size; i++)
    {
        x[i] = a[i] + b[i];
    }
}

void vecSum(double *a, double coef, double *b, double *x, int size)
{
#pragma omp parallel for
    for (int i = 0; i < size; i++)
    {
        x[i] = a[i] + coef * b[i];
    }
}

void vecDif(double *vec1, double *vec2, double *res, int size)
{
#pragma omp parallel for
    for (int i = 0; i < size; i++)
    {
        res[i] = vec1[i] - vec2[i];
    }
}

void vecDif(double *a, double coef, double *b, double *x, int size)
{
#pragma omp parallel for
    for (int i = 0; i < size; i++)
    {
        x[i] = a[i] - coef * b[i];
    }
}

double vecNorm(double *vec, int size)
{
    double result = 0.0;
    for (int i = 0; i < size; i++)
    {
        result += vec[i] * vec[i];
    }
    return sqrt(result);
}

double error(double *x1, double *x2, int size)
{
    double result = 0.0;
#pragma omp parallel for reduction(+ : result)
    for (int i = 0; i < size; i++)
    {
        result += (x1[i] - x2[i]) * ((x1[i] - x2[i]));
    }
    return sqrt(result);
}

void crsTranspose(CRSMatrix &A, CRSMatrix &out)
{
    std::vector<std::vector<int>> iVec(A.n);
    std::vector<std::vector<double>> dVec(A.n);
    for (int i = 0; i < A.n; i++)
    {
        for (int j = A.rowPtr[i]; j < A.rowPtr[i + 1]; j++)
        {
            iVec[A.colIndex[j]].push_back(i);
            dVec[A.colIndex[j]].push_back(A.val[j]);
        }
    }
    int i = 0;
    for (int j = 0; j < A.n; j++)
    {
        for (int k = 0; k < iVec[j].size(); k++)
        {
            out.val[i] = dVec[j][k];
            out.colIndex[i] = iVec[j][k];
            i++;
        }
        out.rowPtr[j + 1] = out.rowPtr[j] + iVec[j].size();
    }
}

void SLE_Solver_CRS_BICG(CRSMatrix &A, double *b, double eps, int max_iter, double *x, int &count)
{
    CRSMatrix At = {A.n, A.n, A.nz, std::vector<double>(A.nz), std::vector<int>(A.nz), std::vector<int>(A.n + 1)};
    crsTranspose(A, At);

    auto size = A.n;
    std::fill(x, x + size, 0.0);

    auto r = new double[size]{}, r_ = new double[A.n]{}, rn = new double[size]{}, rn_ = new double[A.n]{},
            p = new double[size]{}, p_ = new double[size]{}, xn = new double[size]{};
    std::copy(b, b + size, r);
    std::copy(b, b + size, r_);
    std::copy(b, b + size, p);
    std::copy(b, b + size, p_);

    auto *temp = new double[size];

    int counter = 0;
    do
    {
        counter++;

        matmul(A, p, temp);
        double alpha = dot(r, r_, size) / dot(temp, p_, size);
        vecSum(x, alpha, p, xn, size);

        vecDif(r, alpha, temp, rn, size);
        matmul(At, p_, temp);
        vecDif(r_, alpha, temp, rn_, size);

        double beta = dot(rn, rn_, size) / dot(r, r_, size);

        if (error(x, xn, size) < eps || beta == 0.0)
        {
            std::copy(xn, xn + size, x);
            break;
        }

        vecSum(rn, beta, p, p, size);    // TODO: Check if correct
        vecSum(rn_, beta, p_, p_, size); // TODO: Check if correct
        std::swap(r, rn);
        std::swap(r_, rn_);
        std::copy(xn, xn + size, x);

    } while (counter < max_iter);
    count = counter;
}

int main(int argc, char *argv[])
{
    int SIZE = 300;
    auto x = new double[SIZE]{};
    auto b = generateVector(SIZE);
    auto matrix = generateCRSMatrix(SIZE);

    int count;

    // CRSMatrix matrix{1, 1, 1, std::vector<double>({1.0}), std::vector<int>({0}), std::vector<int>({0, 1})};
    // auto b = new double[]{2};

//    omp_set_num_threads(1);
//    auto begin = std::chrono::steady_clock::now();
    auto runtime = omp_get_wtime();
    SLE_Solver_CRS_BICG(matrix, b, 1e-10, 100000, x, count);
    runtime = omp_get_wtime() - runtime;
    std::cout << "Runtime = " << runtime << std::endl;
//    auto end = std::chrono::steady_clock::now();
//    std::cout << "Time: " << std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() << "ms"
//              << std::endl;

    auto temp1 = new double[SIZE]{};
    auto temp2 = new double[SIZE]{};

    matmul(matrix, x, temp1);
    vecDif(temp1, b, temp2, SIZE);
    std::cout << "ERROR:" << std::endl;
    std::cout << vecNorm(temp2, SIZE) / crsMatrixNorm(matrix);
}