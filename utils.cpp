//
// Created by Anastasiia on 03.04.2026.
//
#include "utils.h"

#include <iostream>
#include <random>
#include <iomanip>
#include <cmath>
#include <fstream>
#include <queue>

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

bool isConnected(const Matrix& M, int n) {
    vector<bool> visited(n, false);
    queue<int> q;

    visited[0] = true;
    q.push(0);

    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u = 0; u < n; u++) {
            if (!visited[u] && !isnan(M[v][u]) && M[v][u] != 0.0) {
                visited[u] = true;
                q.push(u);
            }
        }
    }

    for (int i = 0; i < n; i++)
        if (!visited[i]) return false;
    return true;
}

Tree pruferDecode(const vector<int>& code, int n) {
    vector<int> degree(n, 1);
    for (int v : code)
        degree[v]++;
    Tree tree;
    vector<int> c = code; // робоча копія

    for (int i = 0; i < (int)c.size(); i++) {
        for (int v = 0; v < n; v++) {
            if (degree[v] == 1) {
                tree.push_back({v, c[i]});
                degree[v]--;
                degree[c[i]]--;
                break;
            }
        }
    }
    vector<int> remaining;
    for (int v = 0; v < n; v++)
        if (degree[v] == 1)
            remaining.push_back(v);

    // remaining завжди містить рівно 2 вершини
    tree.push_back({remaining[0], remaining[1]});
    return tree;
}

bool treeEdgesExist(const Tree& tree, const Matrix& M) {
    for (auto& [u, v] : tree) {
        if (isnan(M[u][v]) || M[u][v] == 0.0)
            return false;
    }
    return true;
}

vector<Tree> getAllValidTrees(const Matrix& M, int n) {
    vector<Tree> validTrees;

    int codeLen  = n - 2;
    long long total = 1;
    for (int i = 0; i < codeLen; i++) total *= n;

    vector<int> code(codeLen);

    for (long long num = 0; num < total; num++) {
        // Розкладаємо num у код Прюфера
        long long tmp = num;
        for (int i = codeLen - 1; i >= 0; i--) {
            code[i] = tmp % n;
            tmp /= n;
        }
        Tree tree = pruferDecode(code, n);
        if (treeEdgesExist(tree, M))
            validTrees.push_back(tree);
    }

    return validTrees;
}

Matrix buildFullMatrix(const Tree& tree, const Matrix& M, int n) {
    vector<vector<pair<int,double>>> adj(n);
    for (auto& [u, v] : tree) {
        double w = M[u][v];
        adj[u].push_back({v, w});
        adj[v].push_back({u, 1.0 / w});
    }

    vector<double> ratio(n, 0.0);
    vector<bool>   visited(n, false);
    queue<int> q;

    ratio[0]    = 1.0;
    visited[0]  = true;
    q.push(0);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (auto& [u, w] : adj[v]) {
            if (!visited[u]) {
                ratio[u] = ratio[v] / w;
                visited[u] = true;
                q.push(u);
            }
        }
    }
    Matrix full(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            full[i][j] = ratio[i] / ratio[j];

    return full;
}

vector<double> computePriorityVector(const Matrix& full, int n) {
    int last = n - 1;
    double sum = 0.0;
    for (int i = 0; i < n; i++)
        sum += full[i][last];

    vector<double> w(n);
    for (int i = 0; i < n; i++)
        w[i] = full[i][last] / sum;

    return w;
}

vector<double> arithmeticMean(const vector<vector<double>>& vectors, int n) {
    vector<double> w(n, 0.0);
    int K = vectors.size();
    for (auto& v : vectors)
        for (int i = 0; i < n; i++)
            w[i] += v[i];
    for (int i = 0; i < n; i++)
        w[i] /= K;
    return w;
}

vector<double> geometricMean(const vector<vector<double>>& vectors, int n) {
    vector<double> w(n, 0.0);
    int K = vectors.size();

    for (auto& v : vectors)
        for (int i = 0; i < n; i++)
            w[i] += log(v[i]);

    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        w[i] = exp(w[i] / K);
        sum += w[i];
    }
    for (int i = 0; i < n; i++)
        w[i] /= sum;

    return w;
}

void printPriorityVector(const vector<double>& w, const string& label) {
    cout << "\nВектор пріоритетів (" << label << "):\n";
    cout << fixed << setprecision(6);
    double sum = 0.0;
    for (int i = 0; i < (int)w.size(); i++) {
        cout << "  w[" << i+1 << "] = " << w[i] << "\n";
        sum += w[i];
    }
    cout << "  Σ = " << sum << " (має бути ≈ 1.0)\n";
}