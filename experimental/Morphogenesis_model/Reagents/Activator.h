//
// Created by Sirotin Dmitry on 01.05.2022.
//
#include "ApproximationSolution.h"
#include "../Headers/StartConditions.h"
#ifndef UNTITLED_ACTIVATOR_H
#define UNTITLED_ACTIVATOR_H

class Activator : public ApproximationSolution{
public:

    Activator(size_t n_1, size_t n_2, size_t m): ApproximationSolution(n_1, n_2, m){};

    double F_1(ApproximationSolution& substrat, size_t i, size_t j, size_t layer){
        return theta*pow(V[j][i][layer], 2)*substrat.V[j][i][layer]-mu*V[j][i][layer];
    }

    void calcDiscrepancy(ApproximationSolution& substrat, ApproximationSolution& reagent,
                          double param_x, double param_y, double tao, size_t layer) override {
        for (int j = 1; j < V.size()-1; j++){
            for (int i = 1; i < V[0].size()-1; i++){
                r[j][i] = centerParam*V[j][i][layer] + ((V[j][i-1][layer]+V[j][i+1][layer])*D_1)/param_x +
                        ((V[j-1][i][layer]+V[j+1][i][layer])*D_1)/param_y - V[j][i][layer-1]/tao -
                        F_1(substrat,i, j, layer-1);
            }
        }
    }


    void calcAH(double param_x, double param_y) override {
            for (int j = 1; j < V.size()-1; j++){
        for (int i = 1; i < V[0].size()-1; i++){
            AH[j][i] = centerParam*H[j][i]+((H[j][i-1]+H[j][i+1])*D_1)/param_x +
                    ((H[j-1][i]+H[j+1][i])*D_1)/param_y;
        }
    }
}
};

#endif //UNTITLED_ACTIVATOR_H
