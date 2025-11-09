#include <iostream>
#include <fstream>
using namespace std;

// Функція для виділення динамічної матриці
int** createAdjMatrix(int n) {
    int** adj = new int* [n];
    for (int i = 0; i < n; i++) {
        adj[i] = new int[n] {0};
    }
    return adj;
}

// Функція для звільнення матриці
void deleteAdjMatrix(int** adj, int n) {
    for (int i = 0; i < n; i++) delete[] adj[i];
    delete[] adj;
}

// Функція для зчитування графа з файлу
void readGraphFromFile(const string& filename, int& n, int& m, int** adj) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Error: cannot open file!\n";
        exit(1);
    }
    fin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        fin >> u >> v;
        adj[u - 1][v - 1] = 1;
    }
    fin.close();
}

// Функція для обчислення вхідних та вихідних степенів
void calculateDegrees(int** adj, int n, int* inDeg, int* outDeg) {
    for (int i = 0; i < n; i++) {
        inDeg[i] = 0;
        outDeg[i] = 0;
        for (int j = 0; j < n; j++) {
            outDeg[i] += adj[i][j];
            inDeg[i] += adj[j][i];
        }
    }
}

// Функція для виводу висячих та ізольованих вершин
void printHangingAndIsolated(int* inDeg, int* outDeg, int n) {
    bool hasHanging = false;
    bool hasIsolated = false;

    cout << "Hanging vertices: ";
    for (int i = 0; i < n; i++) {
        int total = inDeg[i] + outDeg[i];
        if (total == 1) {
            cout << (i + 1) << " ";
            hasHanging = true;
        }
    }
    if (!hasHanging) cout << "None";
    cout << endl;

    cout << "Isolated vertices: ";
    for (int i = 0; i < n; i++) {
        int total = inDeg[i] + outDeg[i];
        if (total == 0) {
            cout << (i + 1) << " ";
            hasIsolated = true;
        }
    }
    if (!hasIsolated) cout << "None";
    cout << endl;
}

int main() {
    string inputFile;
    cout << "Enter input file name: ";
    cin >> inputFile;

    int n, m;

    int** adj = createAdjMatrix(100);
    int* inDeg = new int[100] {0};
    int* outDeg = new int[100] {0};

    // Зчитування графа
    readGraphFromFile(inputFile, n, m, adj);

    // Обчислення степенів
    calculateDegrees(adj, n, inDeg, outDeg);

    // Вивід висячих та ізольованих вершин
    printHangingAndIsolated(inDeg, outDeg, n);

    deleteAdjMatrix(adj, 100);
    delete[] inDeg;
    delete[] outDeg;

    return 0;
}
