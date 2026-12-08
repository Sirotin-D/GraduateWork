//
// Created by Sirotin Dmitry on 26.04.2022.
//

#include "../Reagents/ApproximationSolution.h"

#ifndef UNTITLED_GENERALFUNCTIONS_H
#define UNTITLED_GENERALFUNCTIONS_H


struct InitializeMathVector{
    double coeff_1;
    double coeff_2;
    double coeff_3;
};

struct InitializeCoeff{
    InitializeMathVector C;
    InitializeMathVector M;
    double alph;
    double beth;
};


static void initializeStartConditions(ApproximationSolution& V_1,
                                      ApproximationSolution& V_2,
                                      ApproximationSolution& V_3,
                                      InitializeCoeff conditions){
    size_t column = V_1.V[0].size();
    size_t raw = V_1.V.size();

    double h_2 = (b-a)/(double)raw;
    double h_1 = (d-c)/(double)column;

    for (int j = 0; j < raw; j++){
        for (int i = 0; i < column; i++){
            double temp = cos(conditions.alph*PI*(i*h_1)) * cos(conditions.beth*PI*(j*h_2));
            V_1.V[j][i][0] = conditions.C.coeff_1 + conditions.M.coeff_1 * temp;
            V_2.V[j][i][0] = conditions.C.coeff_2 + conditions.M.coeff_2 * temp;
            V_3.V[j][i][0] = conditions.C.coeff_3 + conditions.M.coeff_3 * temp;
        }
    }
}






#endif //UNTITLED_GENERALFUNCTIONS_H
