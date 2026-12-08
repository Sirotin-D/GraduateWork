//
// Created by Sirotin Dmitry on 02.05.2022.
//
#include "ApproximationSolution.h"
#ifndef UNTITLED_SUBSTRAT_H
#define UNTITLED_SUBSTRAT_H

class Substrat: public ApproximationSolution{

public:

    Substrat(size_t n_1, size_t n_2, size_t m): ApproximationSolution(n_1, n_2, m){};

    double F_2(ApproximationSolution& activator,
               ApproximationSolution& reagent,
               size_t i,
               size_t j,
               size_t layer){
        return thetazero - theta* pow(activator.V[j][i][layer], 2)*V[j][i][layer] - rho*V[j][i][layer]-
        GAMMA*V[j][i][layer]*reagent.V[j][i][layer];
    }

    void calcDiscrepancy(ApproximationSolution& activator, ApproximationSolution & reagent,
                          double param_x, double param_y, double tao, size_t layer) override {
        for (int j = 1; j < V.size()-1; j++){
            for (int i = 1; i < V[0].size()-1; i++){
                r[j][i] = centerParam*V[j][i][layer] + ((V[j][i-1][layer]+V[j][i+1][layer])*D_2)/param_x+
                        ((V[j-1][i][layer]+V[j+1][i][layer])*D_2)/param_y - V[j][i][layer-1]/tao -
                                 F_2(activator, reagent,i, j, layer-1);
            }
        }
    }

    void calcAH(double param_x, double param_y) override {
        for (int j = 1; j < V.size()-1; j++){
            for (int i = 1; i < V[0].size()-1; i++){
                AH[j][i] = centerParam*H[j][i]+((H[j][i-1]+H[j][i+1])*D_2)/param_x +
                           ((H[j-1][i]+H[j+1][i])*D_2)/param_y;
            }
        }
    }
};

#endif //UNTITLED_SUBSTRAT_H
