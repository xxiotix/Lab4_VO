//
// Created by Anastasiia on 03.04.2026.
//
#ifndef LAB3_UTILS_H
#define LAB3_UTILS_H
#include <string>
#include <vector>

using Matrix = std::vector<std::vector<double>>;

Matrix generateIncompleteMatrix(int n, double missingProb);
void printIncompleteMatrix(Matrix M);
bool saveIncompleteMatrix(const Matrix& M, const std::string& fileName);
struct Edge {
    int u;
    int v;
    double weight;
};
std::vector<Edge> matrixToGraph(const Matrix& M);
void printGraph(const std::vector<Edge>& edges);
#endif //LAB3_UTILS_H