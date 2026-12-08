#include <cuda_runtime.h>
#include <stdio.h>
#include <stdlib.h>

extern "C" void solve(const int* A, const int* B, int* C, int N);

void verificar_cuda(cudaError_t status) {
    if (status != cudaSuccess) {
        fprintf(stderr, "Erro CUDA: %s\n", cudaGetErrorString(status));
        exit(EXIT_FAILURE);
    }
}

void imprimir_vetor(const char* nome, const int* vetor, int N) {
    printf("%s = [", nome);

    for (int i = 0; i < N; i++) {
        printf("%d", vetor[i]);

        if (i < N - 1) {
            printf(", ");
        }
    }

    printf("]\n");
}

int main() {
    int A[] = {1, 2, 3, 4};
    int B[] = {5, 6, 7, 8};

    const int N = sizeof(A) / sizeof(A[0]);
    static_assert(sizeof(A) == sizeof(B), "Os vetores devem ter o mesmo tamanho");
    int C[N] = {};
    size_t bytes = N * sizeof(int);

    int* d_A = nullptr;
    int* d_B = nullptr;
    int* d_C = nullptr;

    verificar_cuda(cudaMalloc((void**)&d_A, bytes));
    verificar_cuda(cudaMalloc((void**)&d_B, bytes));
    verificar_cuda(cudaMalloc((void**)&d_C, bytes));

    verificar_cuda(cudaMemcpy(d_A, A, bytes, cudaMemcpyHostToDevice));
    verificar_cuda(cudaMemcpy(d_B, B, bytes, cudaMemcpyHostToDevice));

    solve(d_A, d_B, d_C, N);
    verificar_cuda(cudaGetLastError());
    verificar_cuda(cudaDeviceSynchronize());

    verificar_cuda(cudaMemcpy(C, d_C, bytes, cudaMemcpyDeviceToHost));

    imprimir_vetor("A", A, N);
    imprimir_vetor("B", B, N);
    imprimir_vetor("C", C, N);

    verificar_cuda(cudaFree(d_A));
    verificar_cuda(cudaFree(d_B));
    verificar_cuda(cudaFree(d_C));

    return EXIT_SUCCESS;
}
