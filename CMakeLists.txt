cmake_minimum_required(VERSION 3.15)
project(GraduateWork CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)

add_executable(Tests
	Tests/main.cpp
	GraduateWork/core/Algorithm.cpp
	GraduateWork/core/GeneralFunctions.cpp
	GraduateWork/core/SerialAlgorithm.cpp
	GraduateWork/core/ParallelAlgorithm.cpp
)
target_include_directories(Tests PRIVATE GraduateWork/core)
target_link_libraries(Tests PRIVATE OpenMP::OpenMP_CXX)

enable_testing()
add_test(NAME core COMMAND Tests)
