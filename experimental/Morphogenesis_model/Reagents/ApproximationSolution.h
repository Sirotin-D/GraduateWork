//
// Created by Sirotin Dmitry on 30.04.2022.
//

#include "../Headers/Constants.h"

#include <cmath>
#include <typeinfo>


#ifndef UNTITLED_APPROXIMATIONSOLUTION_H
#define UNTITLED_APPROXIMATIONSOLUTION_H

class ApproximationSolution{
protected:

    matrix r;
    matrix H;
    matrix AH;
private:



    void resetParameters();

    double getChebyshevNormaOnCurrentLayer();

    void printResultSolutionOnCurrentLayer(double accuracy, bool exact_sol, size_t step_count, size_t layer);

    void updateSolutionBorders(size_t layer);

    void updateGradientBorders();

    void setStartApproximationFromLastLayer(size_t layer){
        for (int j = 0; j < V.size(); j++){
            for (int i = 0; i < V[0].size(); i++){
                V[j][i][layer] = V[j][i][layer -1];
            }
        }
    }

    virtual void calcDiscrepancy(ApproximationSolution& V_1,
                                  ApproximationSolution& V_2,
                                  double param_x, double param_y, double tao, size_t layer) = 0;

    virtual void calcAH(double param_x, double param_y) = 0;

    double calcAHR();

    double calcBetta(double param_x, double param_y, double& Ahh);

    void calcHOnFirstStep();

    void calcH(double betta);

    double calcAHH();

    double calcRH();

    double calcAlpha(double param_x, double param_y, double& Ahh);

public:

    vec3d V;
    double centerParam;
    vector<size_t> iterartions;
    ApproximationSolution(size_t n_1, size_t n_2, size_t m);

    void printSolutionOnCurrentLayer(size_t layer);

    void getSolutionOnCurrentLayer(ApproximationSolution& V_1,
                                   ApproximationSolution& V_2,
                                   double param_x, double param_y, double tao,
                                   size_t maxStep, double eps, size_t layer);

    int getAllIterationsOnAllLayers() {
        int allIterations = 0;
        for (int i = 1; i < iterartions.size(); i++) {
            allIterations += iterartions[i];
        }
        return  allIterations;
    }
};



#endif //UNTITLED_APPROXIMATIONSOLUTION_H
