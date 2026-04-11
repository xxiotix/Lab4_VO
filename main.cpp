//
// Created by Anastasiia on 03.04.2026.
//
#include <iostream>
#include <vector>
#include <random>
#include "spanning_tree.h"
#include "combinatorial.h"
#include "utils.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef min
#undef max

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(5, 9);

    int n = dist(gen);
    double missingProbability = 0.3;

    Matrix matrix = generateIncompleteMatrix(n, missingProbability);
    cout << "Згенерована матриця " << n << "x" << n << " з ймовірністю пропусків = " << missingProbability << ":" << endl;
    printIncompleteMatrix(matrix);

    //if (saveIncompleteMatrix(matrix, "../incomplete_matrix.txt")) {
    //    cout << "Матриця успішно збережена у файл.\n";
    //}

    std::vector<Edge> edges = matrixToGraph(matrix);
    printGraph(edges);

    // Обчислення вектора пріоритетів
    try {
        vector<double> wArith = computePriorityVector(matrix, AveragingMode::ARITHMETIC);
        vector<double> wGeom  = computePriorityVector(matrix, AveragingMode::GEOMETRIC);

        cout << "\nВектор пріоритетів (середнє арифметичне):\n";
        for (int i = 0; i < n; i++) {
            cout << "  w[" << i << "] = " << wArith[i] << "\n";
        }

        cout << "\nВектор пріоритетів (середнє геометричне):\n";
        for (int i = 0; i < n; i++) {
            cout << "  w[" << i << "] = " << wGeom[i] << "\n";
        }

    } catch (const runtime_error& e) {
        cout << "Помилка: " << e.what() << "\n";
    }


    return 0;
}