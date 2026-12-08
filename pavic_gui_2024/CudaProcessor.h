#pragma once
#include <cstddef>
// Interface C da DLL nativa: nomes exportados sem name mangling.
#ifdef _WIN32
#define PAVIC_EXPORT __declspec(dllexport)
#else
#define PAVIC_EXPORT
#endif
extern "C" PAVIC_EXPORT int cudaApply(const unsigned char* input, unsigned char* output,
    int width, int height, int filter, double* elapsedMs, float* kernelMs, char* error, size_t errorSize);
extern "C" PAVIC_EXPORT int cudaPrepare(char* name, size_t nameSize, char* error, size_t errorSize);
