#ifndef COMBINATORIAL_H
#define COMBINATORIAL_H

#include "utils.h"
#include "spanning_tree.h"
#include <vector>
#include <cmath>
#include <stdexcept>

using namespace std;

// Два режими усереднення (усереднення = як рахувати "середнє" з багатьох векторів)
enum class AveragingMode {
    ARITHMETIC, // звичайне середнє: (a + b + c) / 3
    GEOMETRIC   // геометричне середнє: кубічний корінь з (a * b * c)
                // на практиці: exp( (ln(a) + ln(b) + ln(c)) / 3 )
};

// =============================================================
// ГОЛОВНА ФУНКЦІЯ: computePriorityVector
//
// Чому "функція", а не "процедура":
//   Процедура — нічого не повертає (void), результат кладе
//   в параметр який передали за посиланням (&).
//   Функція — повертає результат через return.
//   Тут обрано функцію: зручніше читати і використовувати.
//
// Вхід:  M    — матриця парних порівнянь (NaN = відсутній елемент)
//        mode — спосіб усереднення
// Вихід: вектор пріоритетів {w[0], w[1], ..., w[n-1]}
//        причому w[0] + w[1] + ... + w[n-1] = 1
//
// Алгоритм:
//   1. Зібрати всі наявні ребра з матриці
//   2. Знайти всі покривні дерева (перебором комбінацій)
//   3. Для кожного дерева — обчислити вектор пріоритетів
//   4. Усереднити всі вектори → результат
// =============================================================
inline vector<double> computePriorityVector(
    const Matrix& M,
    AveragingMode mode = AveragingMode::GEOMETRIC)
{
    int n = (int)M.size();

    // Збираємо наявні ребра (matrixToGraph вже є у utils.cpp)
    vector<Edge> allEdges = matrixToGraph(M);

    // Знаходимо всі покривні дерева
    vector<vector<Edge>> trees = getAllSpanningTrees(allEdges, n);

    if (trees.empty())
        throw runtime_error("Немає покривних дерев — деякі об'єкти взагалі не порівнювались");

    int count = (int)trees.size();

    // accumulator[i] накопичує суму (або суму логарифмів) для вузла i
    vector<double> accumulator(n, 0.0);

    for (const vector<Edge>& tree : trees) {
        vector<double> w = computeTreePriorities(tree, M, n);

        if (mode == AveragingMode::ARITHMETIC) {
            for (int i = 0; i < n; i++) accumulator[i] += w[i];
        } else {
            // Геометричне середнє через логарифми:
            // exp( (ln(w1) + ln(w2) + ... + ln(wk)) / k )
            for (int i = 0; i < n; i++) accumulator[i] += log(w[i]);
        }
    }

    // Обчислюємо фінальне значення кожного елемента
    vector<double> result(n);
    double sum = 0.0;

    for (int i = 0; i < n; i++) {
        if (mode == AveragingMode::ARITHMETIC) {
            result[i] = accumulator[i] / count;
        } else {
            result[i] = exp(accumulator[i] / count);
        }
        sum += result[i];
    }

    // Нормалізація (щоб сума була рівно 1.0)
    for (int i = 0; i < n; i++) result[i] /= sum;

    return result;
}

#endif // COMBINATORIAL_H
