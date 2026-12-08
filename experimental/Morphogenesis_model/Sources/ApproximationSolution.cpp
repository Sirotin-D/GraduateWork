//
// Created by Sirotin Dmitry on 30.04.2022.
//
#include "../Reagents/ApproximationSolution.h"


ApproximationSolution::ApproximationSolution(size_t n_1, size_t n_2, size_t m) {
    V.assign((n_2+1),vector<vector<double>>(n_1+1, vector<double>(m+1)));
    r.assign((n_2+1),vector<double>(n_1+1));
    H.assign((n_2+1),vector<double>(n_1+1));
    AH.assign((n_2+1),vector<double>(n_1+1));
    centerParam = 0;
    iterartions.assign(m+1, 0);
}

void ApproximationSolution::resetParameters() {
    for (int j = 0; j < r.size(); j++){
        for (int i = 0; i < r[0].size(); i++){
            r[j][i] = 0;
            H[j][i] = 0;
            AH[j][i] = 0;
        }
    }
}

double ApproximationSolution::getChebyshevNormaOnCurrentLayer() {
    double max = 0;
    for (int j = 1; j < r.size() - 1; j++) {
        for (int i = 1; i < r[0].size() - 1; i++) {
            if (abs(r[j][i]) > max) {
                max = abs(r[j][i]);
            }
        }
    }
    return max;
}

void ApproximationSolution::printResultSolutionOnCurrentLayer(double accuracy, bool exact_sol,
                                                              size_t step_count, size_t layer) {
    cout << "Calculation "<< typeid(*this).name() << " on layer {" << layer << "} is over\n";
    if (exact_sol){
        cout << "SEARCHED EXACT SOLUTION\n";
    }
    cout << "Total iterations: " << step_count << endl;
    cout << "Achievement accuracy: " << accuracy << endl;
    cout << "Chebyshev norma of Discrepancy: " << getChebyshevNormaOnCurrentLayer() << endl;
//  cout << "Error of SLAE solution: " << getSLAEAccuracySolution();
    cout << "Solution:\n";
    printSolutionOnCurrentLayer(layer);
}

void ApproximationSolution::updateSolutionBorders(size_t layer) {
    size_t m = V.size() - 1;
    size_t n = V[0].size() - 1;
    for (int j = 1; j < m; j++){
        V[j][0][layer] = V[j][1][layer];
        V[j][n][layer] = V[j][n-1][layer];
    }
    for (int i = 0; i < n+1; i++){
        V[0][i][layer] = V[1][i][layer];
        V[m][i][layer] = V[m-1][i][layer];
    }
}

void ApproximationSolution::updateGradientBorders() {
    size_t m = H.size() - 1;
    size_t n = H[0].size() - 1;
    for (int j = 1; j < m; j++){
        H[j][0] = H[j][1];
        H[j][n] = H[j][n-1];
    }

    for (int i = 0; i < n+1; i++){
        H[0][i] = H[1][i];
        H[m][i] = H[m-1][i];
    }
}

void ApproximationSolution::printSolutionOnCurrentLayer(size_t layer) {
    cout << "Layer: " << layer << endl;
    cout << "Y\\X |";
    int p = 0;
    while (p < V[0].size()){
        cout << "   " << setw(6) << p << "|";
        p++;
    }
    cout << endl;
    for (int j = 0; j < V.size(); j++){
//            cout << j << "   |";
        if (j < 10){
            cout << j << "   |";
        }
        else{
            cout << j << "  |";
        }
        for (int i = 0; i < V[0].size(); i++){
            cout << "   " << setw(6) << ceil(V[j][i][layer]*1000)/1000 << "|";
        }
        cout << endl;
    }
    cout << endl;
}

//void ApproximationSolution::calcAH(double param_x, double param_y) {
//    for (int j = 1; j < V.size()-1; j++){
//        for (int i = 1; i < V[0].size()-1; i++){
//            AH[j][i] = centerParam*H[j][i]+((H[j][i-1]+H[j][i+1])*)/param_x +
//                       (H[j-1][i]+H[j+1][i])/param_y;
//        }
//    }
//}

double ApproximationSolution::calcAHR() {
    double temp = 0;
    for (int j = 1; j < V.size()-1; j++){
        for (int i = 1; i < V[0].size()-1; i++){
            temp += AH[j][i]*r[j][i];
        }
    }
    return temp;
}

double ApproximationSolution::calcBetta(double param_x, double param_y, double& Ahh){
    calcAH(param_x, param_y);
//    cout << "AH:\n";
//    printMatrix(AH);
    double temp = calcAHR();
//    cout << "AHR = " << temp << endl;
//    cout << "Ahh = " << Ahh << endl;
    return temp/Ahh;
}

void ApproximationSolution::calcH(double betta) {
    for (int j = 1; j < V.size()-1; j++){
        for (int i = 1; i < V[0].size()-1; i++){
//            cout << "H[" << j << "][" << i << "] = " << H[j][i] << endl;
//            cout << "-r[" << j << "][" << i << "] = " << -r[j][i] << endl;
//            cout << "betta = " << betta << endl;
            double H_old = H[j][i];
//            cout << "H_old = " << H_old << endl;
//            H[j][i] = -r[j][i]+H[j][i]*betta;
//            cout << "H_old * betta = " << H_old * betta << endl;
            H[j][i] = -r[j][i] + H_old * betta;
//            cout << "H[" << j << "][" << i << "] = " << H[j][i] << endl;
        }
    }
//    cout << "New Gradient without update:\n";
//    printMatrix(H);
//    cout << "New Gradient after update borders:\n";
    updateGradientBorders();
//    printMatrix(H);
}

double ApproximationSolution::calcAHH() {
    double temp = 0;
    for (int j = 1; j < V.size()-1; j++){
        for (int i = 1; i < V[0].size()-1; i++){
            temp+= AH[j][i]*H[j][i];
        }
    }
    return temp;
}

double ApproximationSolution::calcRH() {
    double temp = 0;
    for (int j = 1; j < V.size()-1; j++){
        for (int i = 1; i < V[0].size()-1; i++){
            temp+= H[j][i]*r[j][i];
        }
    }
    return temp;
}

double ApproximationSolution::calcAlpha(double param_x, double param_y, double &Ahh) {
    Ahh = 0;
    calcAH(param_x, param_y);
//    cout << "New AH:\n";
//    printMatrix(AH);

    double RH = calcRH();
//    cout << "RH = " << RH << endl;

    Ahh = calcAHH();
//    cout << "Ahh = " << Ahh << endl;
    return -RH/Ahh;
}

void ApproximationSolution::getSolutionOnCurrentLayer(ApproximationSolution& solution,
                                                      ApproximationSolution& alsoSolution,
                                                      double param_x, double param_y, double tao,
                                                      size_t maxStep, double eps, size_t layer) {

    resetParameters();
    setStartApproximationFromLastLayer(layer);
    cout << "Решаем : " << typeid(*this).name() << endl;
//    cout << "Solution before starting CG\n";
//    printSolutionOnCurrentLayer(layer);
    double alpha, Ahh = 1.0;
    size_t step_count = 0;
    double eps_curr = 0;
    double accuracy = 0;
    double v_old = 0;
    bool exactSol = false;

    do {
        calcDiscrepancy(solution, alsoSolution, param_x, param_y, tao, layer);
//        cout << "Discr:\n";
//        printMatrix(r);
        if (getChebyshevNormaOnCurrentLayer() < BETHA){
            exactSol = true;
            break;
        }
//        cout << "H before calc betta:\n";
//        printMatrix(H);
        if (step_count == 0){
            calcHOnFirstStep();
        } else {
            double betta = calcBetta(param_x, param_y, Ahh);
//            cout << "Betta [" << step_count << "] = " << betta << endl;
            calcH(betta);
        }
//        cout << "New H:\n";
//        printMatrix(H);
        alpha = calcAlpha(param_x, param_y, Ahh);
//        cout << "Alpha[" << step_count << "] = " << alpha << endl;
        accuracy = 0;
        for (int j = 1; j < V.size()-1; j++){
            for (int i = 1; i < V[0].size()-1; i++){
                v_old = V[j][i][layer];
                V[j][i][layer] = v_old + alpha*H[j][i];
                eps_curr = abs(V[j][i][layer]-v_old);
                if (eps_curr > accuracy){
                    accuracy = eps_curr;
                }
            }
        }
        step_count++;
        updateSolutionBorders(layer);
//        printSolutionOnCurrentLayer(layer);
    } while (accuracy>eps && step_count<maxStep);
    iterartions[layer] = step_count;
    printResultSolutionOnCurrentLayer(accuracy, exactSol, step_count, layer);
}

void ApproximationSolution::calcHOnFirstStep() {
    for (int j = 1; j < V.size()-1; j++) {
        for (int i = 1; i < V[0].size() - 1; i++) {
            H[j][i] = -r[j][i];
        }
    }
    updateGradientBorders();
}

