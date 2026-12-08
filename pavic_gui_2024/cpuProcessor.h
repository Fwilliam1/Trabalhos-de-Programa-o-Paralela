#pragma once
#include <cstddef>
// Contrato comum: imagem BGRA, quatro bytes por pixel, sem padding.
#ifdef _MANAGED
#pragma managed(push, off)
#endif
// As funcoes de linha podem processar a imagem inteira ou uma parte dela.
void applySepiaRows(const unsigned char* input, unsigned char* output, int width, int height, int startY, int endY);
void applyNegativeRows(const unsigned char* input, unsigned char* output, int width, int height, int startY, int endY);
void applyGrayscaleRows(const unsigned char* input, unsigned char* output, int width, int height, int startY, int endY);
void applyBlurRows(const unsigned char* input, unsigned char* output, int width, int height, int startY, int endY);
// 0: Sepia; 1: Negative; 2: Grayscale; 3: Blur.
int cpuApply(const unsigned char* input, unsigned char* output, int width, int height,
             int filter, unsigned threads, double* elapsedMs, char* error, size_t errorSize);
#ifdef _MANAGED
#pragma managed(pop)
#endif
