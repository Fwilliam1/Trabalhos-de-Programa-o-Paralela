// Processamento sequencial e paralelo na CPU.
#include "cpuProcessor.h"
#include <chrono>
#include <thread>
#include <vector>
#include <cstdio>
#include <exception>
#include <stdexcept>
#include <limits>

// Windows Bitmap Format32bppArgb armazena B, G, R e A em memoria.
// Cada funcao recebe uma faixa de linhas [startY, endY).

void applySepiaRows(const unsigned char* input, unsigned char* output,
                    int width, int height, int startY, int endY)
{
    // Percorre primeiro as linhas, depois as colunas.
    for (int y = startY; y < endY; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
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
            output[i + 3] = input[i + 3]; // Preserva a transparencia.
        }
    }
}

void applyNegativeRows(const unsigned char* input, unsigned char* output,
                    int width, int height, int startY, int endY)
{
    // Percorre primeiro as linhas, depois as colunas.
    for (int y = startY; y < endY; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            size_t i = (static_cast<size_t>(y) * width + x) * 4;
            int b = input[i];
            int g = input[i + 1];
            int r = input[i + 2];
            output[i] = 255 - b;
            output[i + 1] = 255 - g;
            output[i + 2] = 255 - r;
            output[i + 3] = input[i + 3]; // Preserva a transparencia.
        }
    }
}

void applyGrayscaleRows(const unsigned char* input, unsigned char* output,
                    int width, int height, int startY, int endY)
{
    // Percorre primeiro as linhas, depois as colunas.
    for (int y = startY; y < endY; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            size_t i = (static_cast<size_t>(y) * width + x) * 4;
            int b = input[i];
            int g = input[i + 1];
            int r = input[i + 2];
            int gray = (299 * r + 587 * g + 114 * b) / 1000;
            output[i] = static_cast<unsigned char>(gray);
            output[i + 1] = static_cast<unsigned char>(gray);
            output[i + 2] = static_cast<unsigned char>(gray);
            output[i + 3] = input[i + 3]; // Preserva a transparencia.
        }
    }
}

void applyBlurRows(const unsigned char* input, unsigned char* output,
                    int width, int height, int startY, int endY)
{
    // Percorre primeiro as linhas, depois as colunas.
    for (int y = startY; y < endY; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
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
            output[i + 3] = input[i + 3]; // Preserva a transparencia.
        }
    }
}

// Escolhe uma funcao de filtro. O algoritmo de cada filtro permanece separado.
void processRows(const unsigned char* input, unsigned char* output,
                 int width, int height, int filter, int startY, int endY)
{
    switch (filter)
    {
        case 0: applySepiaRows(input, output, width, height, startY, endY); break;
        case 1: applyNegativeRows(input, output, width, height, startY, endY); break;
        case 2: applyGrayscaleRows(input, output, width, height, startY, endY); break;
        case 3: applyBlurRows(input, output, width, height, startY, endY); break;
    }
}

int cpuApply(const unsigned char* input, unsigned char* output, int width, int height,
             int filter, unsigned threads, double* elapsedMs, char* error, size_t errorSize)
{
    try
    {
        if (!input || !output || input == output || !elapsedMs || width <= 0 || height <= 0 ||
            filter < 0 || filter > 3 || threads == 0 ||
            static_cast<size_t>(width) > std::numeric_limits<size_t>::max() / 4 / height)
            throw std::invalid_argument("Parametros invalidos");

        // Uma thread nao cria threads adicionais: e a referencia sequencial.
        const auto start = std::chrono::steady_clock::now();
        if (threads == 1)
        {
            processRows(input, output, width, height, filter, 0, height);
        }
        else
        {
            // Cada thread recebe linhas diferentes, evitando disputa de escrita.
            if (threads > static_cast<unsigned>(height)) threads = height;
            int rowsPerThread = height / static_cast<int>(threads);
            int remainder = height % static_cast<int>(threads);
            int startY = 0;
            std::vector<std::thread> workers;
            workers.reserve(threads);
            try
            {
                for (unsigned t = 0; t < threads; ++t)
                {
                    int endY = startY + rowsPerThread;
                    if (t < static_cast<unsigned>(remainder)) ++endY;
                    workers.emplace_back(processRows, input, output, width, height, filter, startY, endY);
                    startY = endY;
                }
            }
            catch (...)
            {
                // Se falhar a criacao de alguma thread, aguarda as que ja iniciaram.
                for (size_t t = 0; t < workers.size(); ++t)
                    if (workers[t].joinable()) workers[t].join();
                throw;
            }
            // join() impede que o temporizador termine antes dos trabalhadores.
            for (size_t t = 0; t < workers.size(); ++t)
                workers[t].join();
        }
        const auto stop = std::chrono::steady_clock::now();
        *elapsedMs = std::chrono::duration<double, std::milli>(stop - start).count();
        return 0;
    }
    catch (const std::exception& ex)
    {
        if (error && errorSize) std::snprintf(error, errorSize, "%s", ex.what());
        return 1;
    }
}
