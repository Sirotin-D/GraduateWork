#include "../Headers/StartConditions.h"
#include "../Reagents/Activator.h"
#include "../Reagents/Substrat.h"
#include "../Reagents/Reagent.h"
#include "../Reagents/ApproximationSolution.h"
#include <fstream>
int main() {

    cout << "Morphogenesis_model\n";
    size_t n_1, n_2, m;
    cout << "Enter grid partitioning\n";
    cout << "Enter x partitioning: ";
    cin >> n_1;
    cout << "Enter y partitioning: ";
    cin >> n_2;
    cout << "Enter number of layers: ";
    cin >> m;

    size_t startCondition;
    cout << "Enter start conditions:\n";
    cout << "Enter (1) if you want const start conditions, else enter (2) if you want const+cos(x) condition\n";
    cout << "Enter (3) if you want const+cos(y) condition, else enter (4) for const+cos(x)*cos(y) condition: ";
    cin >> startCondition;

    Activator V_1(n_1, n_2, m);
    Substrat V_2(n_1, n_2, m);
    Reagent V_3(n_1, n_2, m);
    InitializeCoeff conditions;

    switch (startCondition) {
        case 1:{
            cout << "Entered const start conditions\n";
            cout << "Enter 3 constants:\nc_1: ";
            cin >> conditions.C.coeff_1;
            cout << "c_2: ";
            cin >> conditions.C.coeff_2;
            cout << "c_3: ";
            cin >> conditions.C.coeff_3;

            conditions.M.coeff_1 = 0.0;
            conditions.M.coeff_2 = 0.0;
            conditions.M.coeff_3 = 0.0;
            conditions.alph = 0.0;
            conditions.beth = 0.0;
            initializeStartConditions(V_1, V_2, V_3, conditions);
            break;
        }

        case 2:{
            cout << "Entered const + cos(x) start conditions\n";
            cout << "Enter 3 constants:\nc_1: ";
            cin >> conditions.C.coeff_1;
            cout << "c_2: ";
            cin >> conditions.C.coeff_2;
            cout << "c_3: ";
            cin >> conditions.C.coeff_3;
            cout << "Enter cos(x) parameter alpha: ";
            cin >> conditions.alph;

            conditions.M.coeff_1 = 0.0;
            conditions.M.coeff_2 = 0.0;
            conditions.M.coeff_3 = 0.0;
            conditions.beth = 0.0;

            initializeStartConditions(V_1, V_2, V_3, conditions);
            break;
        }

        case 3:{
            cout << "Entered const + cos(x) start conditions\n";
            cout << "Enter 3 constants:\nc_1: ";
            cin >> conditions.C.coeff_1;
            cout << "c_2: ";
            cin >> conditions.C.coeff_2;
            cout << "c_3: ";
            cin >> conditions.C.coeff_3;
            cout << "Enter cos(y) parameter beta:\n";
            cin >> conditions.beth;
            conditions.M.coeff_1 = 0.0;
            conditions.M.coeff_2 = 0.0;
            conditions.M.coeff_3 = 0.0;
            conditions.alph = 0.0;

            initializeStartConditions(V_1, V_2, V_3, conditions);
            break;
        }

        case 4:{
            cout << "Entered const + cos(x) start conditions\n";
            cout << "Enter 6 constants:\nc_1: ";
            cin >> conditions.C.coeff_1;
            cout << "c_2: ";
            cin >> conditions.C.coeff_2;
            cout << "c_3: ";
            cin >> conditions.C.coeff_3;
            cout << "m_1: ";
            cin >> conditions.M.coeff_1;
            cout << "m_2: ";
            cin >> conditions.M.coeff_2;
            cout << "m_3: ";
            cin >> conditions.M.coeff_3;
            cout << "Enter cos(x) parameter alpha: ";
            cin >> conditions.alph;
            cout << "Enter cos(y) parameter beta: ";
            cin >> conditions.beth;
            initializeStartConditions(V_1, V_2, V_3, conditions);
            break;
        }
        case 5: {
            conditions.C.coeff_1 = 0.511;
            conditions.C.coeff_2 = 0.138;
            conditions.C.coeff_3 = 1.004;
            conditions.M.coeff_1 = 0.01;
            conditions.M.coeff_2 = 0.005;
            conditions.M.coeff_3 = -0.02;
            conditions.alph = 1.0;
            conditions.beth = 0.0;
            initializeStartConditions(V_1, V_2, V_3, conditions);
            break;
        }
        default:
            break;

    }
    cout << endl;
//    cout << "Start conditions:\n";
//    cout << "V_1:\n";
//    V_1.printSolutionOnCurrentLayer(0);
//    cout << "V_2:\n";
//    V_2.printSolutionOnCurrentLayer(0);
//    cout << "V_3:\n";
//    V_3.printSolutionOnCurrentLayer(0);

    double h_1 = (b - a) / (double)n_1;
    double h_2 = (d - c) / (double)n_2;
    double tao = T / (double)m;

    double param_x = -h_1 * h_1;
    double param_y = -h_2 * h_2;
    cout << "Param_x = " << param_x << endl;
    cout << "Param_y = " << param_y << endl;
    cout << "Tao = " << tao << endl;

    V_1.centerParam = -2.0 * D_1*(1/param_x + 1/param_y)+1/tao;
    V_2.centerParam = -2.0 * D_2*(1/param_x + 1/param_y)+1/tao;
    V_3.centerParam = -2.0 * D_3*(1/param_x + 1/param_y)+1/tao;
    cout << "V_1.centerParam = " << V_1.centerParam << endl;
    cout << "V_2.centerParam = " << V_2.centerParam << endl;
    cout << "V_3.centerParam = " << V_3.centerParam << endl;

    double eps = 0.00000001;
    size_t maxStep = 1000;

    size_t countLayer = 1;
    while(countLayer < m+1) {
        V_1.getSolutionOnCurrentLayer(V_2, V_3, param_x, param_y, tao, maxStep, eps, countLayer);
        V_2.getSolutionOnCurrentLayer(V_1, V_3, param_x, param_y, tao, maxStep, eps, countLayer);
        V_3.getSolutionOnCurrentLayer(V_1, V_2, param_x, param_y, tao, maxStep, eps, countLayer);
        cout << "Всего затрачено итераций на текущем слое: " << V_1.iterartions[countLayer] + V_2.iterartions[countLayer] +
        V_3.iterartions[countLayer] << endl;
        countLayer++;
    }
    cout << "All iterations = " << V_1.getAllIterationsOnAllLayers() + V_2.getAllIterationsOnAllLayers() +
    V_3.getAllIterationsOnAllLayers() << endl;
    ofstream file("out.txt");
    for (int j = 0; j < n_2 + 1; j++) {
        for (int i = 0; i < n_1 + 1; i++) {
            double p = a + i * h_1;
            double E = c + j * h_2;
            file << p << "\t" << E << "\t" << V_1.V[j][i][m] << "\n";
        }
    }


//    system("python show_plot.py");


    return 0;
}
