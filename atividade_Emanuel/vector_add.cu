#include <cuda_runtime.h>

__global__ void vector_add(const int* A, const int* B, int* C, int N) {
    int i = blockIdx.x;

    if (i < N) {
        C[i] = A[i] + B[i];
    }
}

extern "C" void solve(const int* A, const int* B, int* C, int N) {
    if (N <= 0) {
        return;
    }

    int threadsPerBlock = 1;
    int blocksPerGrid = N;

    vector_add<<<blocksPerGrid, threadsPerBlock>>>(A, B, C, N);
    cudaDeviceSynchronize();
}
