cmake_minimum_required(VERSION 3.22)
project(Morphogenesis_model)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled Sources/main.cpp Headers/StartConditions.h Reagents/ApproximationSolution.h Headers/Constants.h Sources/ApproximationSolution.cpp Reagents/Activator.h Reagents/Substrat.h Reagents/Reagent.h)
