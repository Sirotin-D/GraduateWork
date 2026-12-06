#pragma once

#include "SerialAlgorithm.h"
#include "ParallelAlgorithm.h"

inline SolverResult SolveSerial(const SolverParameters& parameters, ProgressSink& progress) {
	SerialAlgorithm algorithm(parameters);
	return algorithm.Solve(progress);
}

inline SolverResult SolveParallel(const SolverParameters& parameters, ProgressSink& progress) {
	ParallelAlgorithm algorithm(parameters);
	return algorithm.Solve(progress);
}
