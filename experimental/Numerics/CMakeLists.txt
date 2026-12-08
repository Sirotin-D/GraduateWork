cmake_minimum_required(VERSION 3.22)
project(Numerics)

set(CMAKE_CXX_STANDARD 14)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++14 -fopenmp")

add_executable(LU LU/LUMain.cpp LU/MatrixPrinter.h)
add_executable(BiCG_Michael BiCG_Michael/main.cpp)
add_executable(BiCGOleg BiCGOleg/BiCGOleg.cpp)
add_executable(ProdBiCG BiCG/main.cpp BiCG/CRSMatrix.h)
add_executable(BiCGTest BiCG/BiCGTestVersion.cpp)
