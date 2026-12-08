// CUDA: cada thread da GPU calcula um pixel, em uma grade 2D.
#include "CudaProcessor.h"
#include <cuda_runtime.h>
#include <chrono>
#include <cstdio>
#include <limits>

__global__ void sepiaKernel(const unsigned char* input, unsigned char* output,
                                 int width, int height)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    // A grade pode conter threads que ficam fora da imagem.
    if (x >= width || y >= height) return;
    size_t i = (static_cast<size_t>(y) * width + x) * 4;
    int b = input[i];
    int g = input[i + 1];
    int r = input[i + 2];
    int red = (393 * r + 769 * g + 189 * b) / 1000;
    int green = (349 * r + 686 * g + 168 * b) / 1000;
    int blue = (272 * r + 534 * g + 131 * b) / 1000;
    output[i] = static_cast<unsigned char>(blue > 255 ? 255 : blue);
    output[i + 1] = static_cast<unsigned char>(green > 255 ? 255 : green);
    output[i + 2] = static_cast<unsigned char>(red > 255 ? 255 : red);
    output[i + 3] = input[i + 3];
}

__global__ void negativeKernel(const unsigned char* input, unsigned char* output,
                                 int width, int height)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    // A grade pode conter threads que ficam fora da imagem.
    if (x >= width || y >= height) return;
    size_t i = (static_cast<size_t>(y) * width + x) * 4;
    int b = input[i];
    int g = input[i + 1];
    int r = input[i + 2];
    output[i] = 255 - b;
    output[i + 1] = 255 - g;
    output[i + 2] = 255 - r;
    output[i + 3] = input[i + 3];
}

__global__ void grayscaleKernel(const unsigned char* input, unsigned char* output,
                                 int width, int height)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    // A grade pode conter threads que ficam fora da imagem.
    if (x >= width || y >= height) return;
    size_t i = (static_cast<size_t>(y) * width + x) * 4;
    int b = input[i];
    int g = input[i + 1];
    int r = input[i + 2];
    int gray = (299 * r + 587 * g + 114 * b) / 1000;
    output[i] = static_cast<unsigned char>(gray);
    output[i + 1] = static_cast<unsigned char>(gray);
    output[i + 2] = static_cast<unsigned char>(gray);
    output[i + 3] = input[i + 3];
}

__global__ void blurKernel(const unsigned char* input, unsigned char* output,
                                 int width, int height)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    // A grade pode conter threads que ficam fora da imagem.
    if (x >= width || y >= height) return;
    size_t i = (static_cast<size_t>(y) * width + x) * 4;
    // Media dos vizinhos validos de uma janela 3 x 3.
    int sumB = 0, sumG = 0, sumR = 0, count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            int xx = x + dx;
            int yy = y + dy;
            if (xx >= 0 && xx < width && yy >= 0 && yy < height) {
                size_t j = (static_cast<size_t>(yy) * width + xx) * 4;
                sumB += input[j];
                sumG += input[j + 1];
                sumR += input[j + 2];
                ++count;
            }
        }
    }
    output[i] = static_cast<unsigned char>(sumB / count);
    output[i + 1] = static_cast<unsigned char>(sumG / count);
    output[i + 2] = static_cast<unsigned char>(sumR / count);
    output[i + 3] = input[i + 3];
}

// Converte erros CUDA em mensagens que a interface consegue apresentar.
int reportError(cudaError_t status, const char* operation, char* error, size_t errorSize)
{
    if (status == cudaSuccess) return 0;
    if (error && errorSize)
        std::snprintf(error, errorSize, "%s: %s", operation, cudaGetErrorString(status));
    return 1;
}

extern "C" PAVIC_EXPORT int cudaPrepare(char* name, size_t nameSize, char* error, size_t errorSize)
{
    int count = 0;
    if (reportError(cudaGetDeviceCount(&count), "cudaGetDeviceCount", error, errorSize)) return 1;
    if (count == 0) {
        if (error && errorSize) std::snprintf(error, errorSize, "Nenhuma GPU CUDA encontrada");
        return 1;
    }
    if (reportError(cudaSetDevice(0), "cudaSetDevice", error, errorSize)) return 1;
    cudaDeviceProp prop;
    if (reportError(cudaGetDeviceProperties(&prop, 0), "cudaGetDeviceProperties", error, errorSize)) return 1;
    // Inicializacao fora do benchmark para evitar custo de primeiro uso.
    if (reportError(cudaFree(nullptr), "Inicializacao CUDA", error, errorSize)) return 1;
    if (name && nameSize) std::snprintf(name, nameSize, "%s", prop.name);
    return 0;
}

extern "C" PAVIC_EXPORT int cudaApply(const unsigned char* input, unsigned char* output,
    int width, int height, int filter, double* elapsedMs, float* kernelMs, char* error, size_t errorSize)
{
    if (!input || !output || input == output || width <= 0 || height <= 0 || filter < 0 || filter > 3 ||
        !elapsedMs || !kernelMs || static_cast<size_t>(width) > (std::numeric_limits<size_t>::max)() / 4 / height)
    {
        if (error && errorSize) std::snprintf(error, errorSize, "Parametros invalidos");
        return 1;
    }

    // Variaveis declaradas antes dos possiveis saltos para a limpeza de recursos.
    size_t bytes = static_cast<size_t>(width) * height * 4;
    unsigned char* d_input = nullptr;
    unsigned char* d_output = nullptr;
    cudaEvent_t begin = nullptr;
    cudaEvent_t end = nullptr;
    dim3 block(16, 16); // 256 threads por bloco.
    dim3 grid((width - 1) / 16 + 1, (height - 1) / 16 + 1);
    int result = 1;
    std::chrono::steady_clock::time_point start;
    cudaError_t status;

    // Os eventos medem somente o kernel; chrono mede o processamento completo.
    if (reportError(cudaEventCreate(&begin), "cudaEventCreate(begin)", error, errorSize)) goto cleanup;
    if (reportError(cudaEventCreate(&end), "cudaEventCreate(end)", error, errorSize)) goto cleanup;
    start = std::chrono::steady_clock::now();

    // 1. Alocar memoria na GPU.
    if (reportError(cudaMalloc(reinterpret_cast<void**>(&d_input), bytes), "cudaMalloc input", error, errorSize)) goto cleanup;
    if (reportError(cudaMalloc(reinterpret_cast<void**>(&d_output), bytes), "cudaMalloc output", error, errorSize)) goto cleanup;

    // 2. Copiar a imagem da RAM para a memoria da GPU.
    if (reportError(cudaMemcpy(d_input, input, bytes, cudaMemcpyHostToDevice), "cudaMemcpy H2D", error, errorSize)) goto cleanup;
    if (reportError(cudaEventRecord(begin), "cudaEventRecord begin", error, errorSize)) goto cleanup;

    // 3. Executar o kernel especifico do filtro escolhido.
    switch (filter)
    {
        case 0: sepiaKernel<<<grid, block>>>(d_input, d_output, width, height); break;
        case 1: negativeKernel<<<grid, block>>>(d_input, d_output, width, height); break;
        case 2: grayscaleKernel<<<grid, block>>>(d_input, d_output, width, height); break;
        case 3: blurKernel<<<grid, block>>>(d_input, d_output, width, height); break;
    }
    if (reportError(cudaGetLastError(), "Lancamento do kernel", error, errorSize)) goto cleanup;
    if (reportError(cudaEventRecord(end), "cudaEventRecord end", error, errorSize)) goto cleanup;

    // 4. Esperar a GPU terminar, pois os kernels sao assincronos.
    if (reportError(cudaDeviceSynchronize(), "cudaDeviceSynchronize", error, errorSize)) goto cleanup;
    if (reportError(cudaEventElapsedTime(kernelMs, begin, end), "cudaEventElapsedTime", error, errorSize)) goto cleanup;

    // 5. Trazer o resultado de volta para a CPU.
    if (reportError(cudaMemcpy(output, d_output, bytes, cudaMemcpyDeviceToHost), "cudaMemcpy D2H", error, errorSize)) goto cleanup;

    // 6. Liberar os buffers da GPU.
    status = cudaFree(d_output); d_output = nullptr;
    if (reportError(status, "cudaFree output", error, errorSize)) goto cleanup;
    status = cudaFree(d_input); d_input = nullptr;
    if (reportError(status, "cudaFree input", error, errorSize)) goto cleanup;
    *elapsedMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    result = 0;

cleanup:
    // Caminho comum de limpeza, inclusive em caso de falha intermediaria.
    if (d_output) cudaFree(d_output);
    if (d_input) cudaFree(d_input);
    if (begin) cudaEventDestroy(begin);
    if (end) cudaEventDestroy(end);
    return result;
}
