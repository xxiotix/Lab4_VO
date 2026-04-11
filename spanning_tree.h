//
// Created by Anastasiia on 06.04.2026.
//

#ifndef LAB3_SPANNING_TREE_H
#define LAB3_SPANNING_TREE_H

#include "utils.h"
#include <vector>
#include <cmath>

using namespace std;

// Перевірка на зв'язність
inline bool isConnected(const vector<Edge>& edges, int n) {
    vector<int> color(n);
    for (int i = 0; i < n; i++) color[i] = i;

    for (const Edge& e : edges) {
        int cu = color[e.u];
        int cv = color[e.v];
        if (cu == cv) continue;

        for (int i = 0; i < n; i++) {
            if (color[i] == cu) color[i] = cv;
        }
    }

    for (int i = 1; i < n; i++) {
        if (color[i] != color[0]) return false;
    }
    return true;
}

// Перебір усіх покривних дерев
inline vector<vector<Edge>> getAllSpanningTrees(const vector<Edge>& allEdges, int n)
{
    vector<vector<Edge>> trees;
    int m = (int)allEdges.size(); // кількість наявних рёбер
    int k = n - 1;                // скільки рёбер потрібно вибрати

    if (m < k) return trees; // рёбер взагалі менше ніж потрібно

    // idx[i] — індекс i-го вибраного ребра у масиві allEdges
    vector<int> idx(k);
    for (int i = 0; i < k; i++) idx[i] = i; // початкова комбінація: {0,1,...,k-1}

    while (true) {
        // Збираємо поточну комбінацію рёбер
        vector<Edge> candidate(k);
        for (int i = 0; i < k; i++) candidate[i] = allEdges[idx[i]];

        // Перевіряємо: чи це покривне дерево?
        if (isConnected(candidate, n)) {
            trees.push_back(candidate);
        }

        // Переходимо до наступної комбінації
        // Знаходимо найправіший індекс який ще можна збільшити
        int i = k - 1;
        while (i >= 0 && idx[i] == m - k + i) i--;
        if (i < 0) break; // всі комбінації перебрані

        idx[i]++;
        for (int j = i + 1; j < k; j++) idx[j] = idx[j-1] + 1;
    }

    return trees;
}

inline vector<double> computeTreePriorities(
    const vector<Edge>& tree,
    const Matrix& M,
    int n)
{
    // Будуємо список сусідів для кожного вузла
    // neighbors[u] = список пар (v, вага ребра u→v)
    vector<vector<pair<int,double>>> neighbors(n);
    for (const Edge& e : tree) {
        neighbors[e.u].push_back({e.v, M[e.u][e.v]});
        neighbors[e.v].push_back({e.u, M[e.v][e.u]}); // зворотне = 1/пряме
    }

    int ref = n - 1; // опорний вузол

    // ratio[i] = a[i][ref], тобто "скільки i коштує відносно ref"
    // Спочатку всі невідомі (-1), крім ref (відносно себе = 1)
    vector<double> ratio(n, -1.0);
    ratio[ref] = 1.0;

    // Черга для обходу дерева (простий BFS — обхід в ширину)
    // "Черга" — просто вектор який ми нарощуємо і йдемо по ньому
    vector<int> queue = {ref};
    for (int qi = 0; qi < (int)queue.size(); qi++) {
        int v = queue[qi];
        for (auto& nb : neighbors[v]) {
            int u = nb.first;
            double w_v_to_u = nb.second; // M[v][u]
            if (ratio[u] < 0) {
                // a[u][ref] = a[u][v] * a[v][ref]
                // a[u][v] = M[u][v] = 1 / M[v][u] = 1 / w_v_to_u
                // тому: ratio[u] = ratio[v] / w_v_to_u
                ratio[u] = ratio[v] / w_v_to_u;
                queue.push_back(u);
            }
        }
    }

    // Нормалізація: ділимо кожен ratio на суму всіх ratio
    double sum = 0.0;
    for (double r : ratio) sum += r;

    vector<double> w(n);
    for (int i = 0; i < n; i++) w[i] = ratio[i] / sum;
    return w;
}

#endif //LAB3_SPANNING_TREE_H