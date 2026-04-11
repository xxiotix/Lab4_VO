//
// Created by Anastasiia on 03.04.2026.
//
#include "utils.h"

#include <iostream>
#include <random>
#include <iomanip>
#include <cmath>
#include <fstream>

using namespace std;

Matrix generateIncompleteMatrix(int n, double missingProb) {
    Matrix M(n, vector<double>(n, 0.0));

    vector<double> values = {
        1.0/9, 1.0/8, 1.0/7, 1.0/6, 1.0/5, 1.0/4, 1.0/3, 1.0/2,
        1, 2, 3, 4, 5, 6, 7, 8, 9
    };
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> valDist(0, values.size() - 1);
    uniform_real_distribution<> probDist(0.0, 1.0);

    for (int i = 0; i < n; i++) {
        M[i][i] = 1.0;
        for (int j = i + 1; j < n; j++) {
            if (probDist(gen) < missingProb) {
                M[i][j] = NAN;
                M[j][i] = NAN;
            }
            else {
                double val = values[valDist(gen)];
                M[i][j] = val;
                M[j][i] = 1/val;
            }
        }
    }
    cout << "Неповна додатна мультиплікативна зворотно-симетрична матриця пірних порівнянь згенерована." << endl;
    return M;
}

void printIncompleteMatrix(Matrix M) {
    cout << fixed << setprecision(2);

    for (int i = 0; i < M.size(); i++) {
        for (int j = 0; j < M[i].size(); j++) {
            if (isnan(M[i][j])) {
                cout << setw(8) << "nan";
            }
            else {
                cout <<  setw(8) << M[i][j] << " ";
            }
        }
        cout << endl;
    }
}

bool saveIncompleteMatrix(const Matrix& M, const string& fileName) {
    ofstream out(fileName);
    if (!out.is_open()) {
        cerr << "Unable to open file" << fileName << endl;
        return false;
    }
    out << fixed << setprecision(2);
    for (int i = 0; i < M.size(); i++) {
        for (int j = 0; j < M[i].size(); j++) {
            if (isnan(M[i][j])) {
                out << setw(8) << "nan";
            }
            else {
                out << setw(8) << M[i][j] << " ";
            }
        }
        out << "\n";
    }
    out.close();
    return true;
}

vector<Edge> matrixToGraph(const Matrix& M) {
    vector<Edge> edges;
    for (int i = 0; i < M.size(); i++) {
        for (int j = i + 1; j < M.size(); j++) {
            if (!isnan(M[i][j])) {
                edges.push_back({i, j, M[i][j]});
            }
        }
    }
    return edges;
}

void printGraph(const vector<Edge>& edges) {
    cout << "Ребра графа:\n";
    for (const auto& e : edges) {
        cout << e.u << " -- " << e.v << " (w = " << e.weight << ")\n";
    }
}