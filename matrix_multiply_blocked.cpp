#include <iostream>
#include <chrono>
#include <cstdlib>
#include <vector>
#include <algorithm>

using Matrix = std::vector<std::vector<double>>;

Matrix allocate_matrix(int n) {
    return Matrix(n, std::vector<double>(n, 0.0));
}

void multiply_naive(const Matrix& A, const Matrix& B, Matrix& C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0.0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

void multiply_blocked(const Matrix& A, const Matrix& B, Matrix& C, int n, int block_size = 64) {
    // Inicializar C
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = 0.0;

    // Algoritmo de multiplicación con bloqueo (loop tiling)
    for (int ii = 0; ii < n; ii += block_size) {
        for (int jj = 0; jj < n; jj += block_size) {
            for (int kk = 0; kk < n; kk += block_size) {
                for (int i = ii; i < std::min(ii + block_size, n); i++) {
                    for (int j = jj; j < std::min(jj + block_size, n); j++) {
                        double sum = C[i][j];
                        for (int k = kk; k < std::min(kk + block_size, n); k++) {
                            sum += A[i][k] * B[k][j];
                        }
                        C[i][j] = sum;
                    }
                }
            }
        }
    }
}

void initialize_matrix(Matrix& M, int n, double value) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            M[i][j] = value + i + j;
}

int main(int argc, char* argv[]) {
    int n          = (argc > 1) ? std::atoi(argv[1]) : 1024;
    int block_size = (argc > 2) ? std::atoi(argv[2]) : 64;

    std::cout << "Multiplicando matrices de " << n << "x" << n
              << " | block_size = " << block_size << std::endl;

    auto A  = allocate_matrix(n);
    auto B  = allocate_matrix(n);
    auto C1 = allocate_matrix(n);
    auto C2 = allocate_matrix(n);

    initialize_matrix(A, n, 1.0);
    initialize_matrix(B, n, 2.0);

    // --- Naive ---
    auto start = std::chrono::high_resolution_clock::now();
    multiply_naive(A, B, C1, n);
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "Tiempo naive:   "
              << std::chrono::duration<double>(end - start).count()
              << " segundos" << std::endl;

    // --- Blocked ---
    start = std::chrono::high_resolution_clock::now();
    multiply_blocked(A, B, C2, n, block_size);
    end = std::chrono::high_resolution_clock::now();
    std::cout << "Tiempo blocked: "
              << std::chrono::duration<double>(end - start).count()
              << " segundos" << std::endl;

    // Verificar correctitud
    bool ok = true;
    for (int i = 0; i < n && ok; i++)
        for (int j = 0; j < n && ok; j++)
            if (std::abs(C1[i][j] - C2[i][j]) > 1e-6) ok = false;
    std::cout << "Verificacion: " << (ok ? "OK" : "ERROR") << std::endl;

    return 0;
}