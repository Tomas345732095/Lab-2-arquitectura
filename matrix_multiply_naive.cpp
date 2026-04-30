#include <iostream>
#include <chrono>
#include <cstdlib>
#include <vector>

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

void initialize_matrix(Matrix& M, int n, double value) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            M[i][j] = value + i + j;
        }
    }
}

int main(int argc, char* argv[]) {
    int n = (argc > 1) ? std::atoi(argv[1]) : 1024;

    std::cout << "Multiplicando matrices de " << n << "x" << n << std::endl;

    auto A = allocate_matrix(n);
    auto B = allocate_matrix(n);
    auto C = allocate_matrix(n);

    initialize_matrix(A, n, 1.0);
    initialize_matrix(B, n, 2.0);

    auto start = std::chrono::high_resolution_clock::now();
    multiply_naive(A, B, C, n);
    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "Tiempo naive: "
              << std::chrono::duration<double>(end - start).count()
              << " segundos" << std::endl;

    return 0;
}