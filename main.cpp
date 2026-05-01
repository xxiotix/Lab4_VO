#include <iostream>
#include <random>
#include "utils.h"
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(5, 9);

    int n = dist(gen);
    double missingProbability = 0.3;

    Matrix matrix = generateIncompleteMatrix(n, missingProbability);
    cout << "Матриця " << n << "x" << n
         << " (ймовірність пропусків = " << missingProbability << "):\n";
    printIncompleteMatrix(matrix);

    if (!isConnected(matrix, n)) {
        cout << "\n[ПОМИЛКА] Граф незв'язний — задача не має розв'язку.\n";
        return 1;
    }
    cout << "\nГраф зв'язний ✓\n";

    vector<Tree> trees = getAllValidTrees(matrix, n);
    cout << "Знайдено валідних дерев: " << trees.size() << "\n";

    if (trees.empty()) {
        cout << "[ПОМИЛКА] Валідних дерев не знайдено.\n";
        return 1;
    }

    vector<vector<double>> allVectors;
    for (auto& tree : trees) {
        Matrix full = buildFullMatrix(tree, matrix, n);
        vector<double> w = computePriorityVector(full, n);
        allVectors.push_back(w);
    }

    vector<double> wAM = arithmeticMean(allVectors, n);
    vector<double> wGM = geometricMean(allVectors, n);

    printPriorityVector(wAM, "середнє арифметичне");
    printPriorityVector(wGM, "середнє геометричне");

    return 0;
}