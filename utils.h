//
// Created by Anastasiia on 03.04.2026.
//
#ifndef LAB3_UTILS_H
#define LAB3_UTILS_H
#include <string>
#include <vector>

using namespace std;

using Matrix = vector<vector<double>>;
using Tree = vector<pair<int, int>>;

// Генерація та вивід МПП
Matrix generateIncompleteMatrix(int n, double missingProb);
void printIncompleteMatrix(Matrix M);

// Перевірка на зв'язність
bool isConnected(const Matrix& M, int n);

// Декодування коду Прюфера
Tree pruferDecode(const vector<int>& code, int n);

// Перевірка, чи всі ребра дерева існують у матриці
bool treeEdgesExist(const Tree& tree, const Matrix& M);

// Перебір всіх кодів Прюфера та повернення всіх валідних дерев
vector<Tree> getAllValidTrees(const Matrix& M, int n);

// Генерація ІУМПП по транзитивності
Matrix buildFullMatrix(const Tree& tree, const Matrix& M, int n);

// Обчислення вектора пріоритетів з ІУМПП (нормалізація останнього стовпця)
vector<double> computePriorityVector(const Matrix& full, int n);

// Усереднення
vector<double> arithmeticMean(const vector<vector<double>>& vectors, int n);
vector<double> geometricMean(const vector<vector<double>>& vectors, int n);

// Виведення вектору пріоритетів
void printPriorityVector(const vector<double>& w, const string& label);
#endif //LAB3_UTILS_H