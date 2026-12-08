<<<<<<< HEAD
# PAVIC / IMPACT LAB — Projeto final didático

Versão de dezembro de 2026. Base conceitual e nomes do projeto do professor Antonio Souto Rodriguez: https://github.com/AntonioRodriguezUFAM/ImpactLab_gui_2025_project (branch master). A interface foi reconstruída com controles individuais, mantendo nomes e ações principais do original e acrescentando um quarto painel para CPU multi-thread. Não é uma cópia linha a linha do formulário do professor.

## 1. Pré-requisitos

- Windows 10/11 x64, Visual Studio ou Build Tools com MSVC, suporte C++/CLI, Windows SDK, MSBuild, .NET Framework 4.8 Developer Pack.
- CUDA Toolkit e driver NVIDIA compatíveis com a GPU e com a versão do MSVC. A versão anterior de MSVC observada no seu terminal foi v145; CUDA 13.2+ tem suporte documentado à série MSVC 195x/VS 2026, mas confirme sua versão exata em `nvcc --version` e na tabela NVIDIA: https://docs.nvidia.com/cuda/cuda-installation-guide-microsoft-windows/index.html
- Abrir o Developer PowerShell do Visual Studio (x64), navegar até a pasta extraída e executar `code .`.

## 2. Primeiro teste: interface e CPU sem CUDA

Execute dentro da pasta PAVIC_Didatico:

```powershell
msbuild .\pavic_gui_2024.sln /t:Rebuild /p:Configuration=Release /p:Platform=x64 /p:BuildCuda=false
```

Se usar exclusivamente o toolset v145 e o MSBuild solicitar v143, acrescente `/p:PlatformToolset=v145`. Não execute se a compilação apresentar erros.

```powershell
.\pavic_gui_2024\bin\x64\Release\pavic_gui_2024.exe
```

O subsistema é Console propositalmente, para observar as mensagens da função main. Não há `/ENTRY:main` manual. Nenhum kernel CUDA nem DLL CUDA é carregado na abertura do formulário. Se não abrir, envie o log de compilação e as mensagens do console. Verifique também `dumpbin /headers .\pavic_gui_2024\bin\x64\Release\pavic_gui_2024.exe | Select-String subsystem`.

Clique em Abrir, selecione `samples/test_pattern.png`, depois Sepia CPU e Sepia MultiThread. O botão Comparar 3 modos mantém os resultados CPU mesmo se a GPU não estiver disponível.

## 3. Compilar com CUDA

Feche o programa antes de recompilar.

```powershell
nvcc --version
nvidia-smi
$env:CUDA_PATH
msbuild .\pavic_gui_2024.sln /t:Rebuild /p:Configuration=Release /p:Platform=x64 /p:BuildCuda=true
```

O MSBuild cria `PavicCuda.dll` junto ao EXE. Por padrão, o código usa arquitetura 75 com PTX. Para GPU anterior à Turing, é necessário um Toolkit que suporte sua arquitetura e configurar `/p:CudaArch=61` ou o valor correspondente. Para RTX 30 (Ampere), por exemplo, `/p:CudaArch=86`; para outros modelos, consulte https://developer.nvidia.com/cuda-gpus. Caso CUDA_PATH esteja ausente, use `/p:CudaRoot="C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v13.2"` ajustando a versão real. Não use `--allow-unsupported-compiler` para esconder incompatibilidade.

```powershell
.\pavic_gui_2024\bin\x64\Release\pavic_gui_2024.exe
```

Abra uma imagem, selecione Sepia, Negativo, Cinza ou Blur 3x3, escolha o número de threads e repetições. Compare os três modos ou clique nos botões individuais. Use `samples/benchmark_1080p.png` para medições mais representativas. O botão Pipeline 3 filtros aplica cinza, negativo e blur em sequência em cada backend.

## 4. Como estudar o código

1. `cpuProcessor.cpp`: funções `applySepiaRows`, `applyNegativeRows`, `applyGrayscaleRows`, `applyBlurRows` — dois laços `for`, acesso BGRA, aritmética e preservação do canal alfa.
2. `cpuApply`: CPU sequencial quando threads=1; CPU multi-thread divide as linhas, distribui o resto e aguarda `join()`.
3. `CudaProcessor.cu`: quatro kernels independentes com grade 2D, um pixel por thread, verificação de bordas, `cudaMalloc`, `cudaMemcpy`, lançamento, sincronização, cópia e `cudaFree` explícitos. `cudaApply` seleciona o kernel; a limpeza comum protege contra vazamentos em caso de erro.
4. `ImageProcessorWrapper.cpp`: converte Bitmap para BGRA, considera o stride, fixa arrays .NET durante chamadas nativas, reconstrói Bitmap. P/Invoke chama a DLL somente ao usar CUDA.
5. `Pavic_gui_2024_Form.h`: controles declarados e configurados individualmente, handlers específicos, benchmarking, quatro painéis, botões de sépia regional e exportação de CSV.
6. `Pavic_gui_2024_Form.cpp`: entrada e inicialização do Windows Forms com log.

## 5. Medição

- CPU: `steady_clock` mede filtro e, na variante paralela, criação e junção das threads.
- GPU total: `steady_clock` mede alocação de buffers, H2D, lançamento/sincronização, leitura dos tempos de evento, D2H e liberação. A criação/destruição dos eventos fica fora desse tempo.
- GPU kernel: eventos CUDA medem o intervalo do kernel, sem transferência de imagem.
- Uma execução de aquecimento por modo; média de N repetições. Conversão do Bitmap, alocação dos arrays gerenciados e exibição não entram nos tempos. O pipeline soma as três medições individuais, não é uma medição de parede completa e faz transferências GPU para cada estágio. Speedup = média CPU single / média do modo comparado.
- O CSV usa ponto decimal e separador ponto-e-vírgula; não inventa resultados. Comparação byte a byte na interface verifica equivalência.

## 6. Testes independentes

MinGW (sem interface):

```powershell
g++ -std=c++17 -O2 -pthread tests/test_cpu.cpp pavic_gui_2024/cpuProcessor.cpp -o teste_cpu.exe
.\teste_cpu.exe
```

MSVC (Developer PowerShell):

```powershell
cl /nologo /EHsc /std:c++17 /O2 tests\test_cpu.cpp pavic_gui_2024\cpuProcessor.cpp /Fe:teste_cpu.exe
.\teste_cpu.exe
```

Para teste nativo CUDA, compile no Developer PowerShell x64 (ajuste sm_75 ao hardware):

```powershell
nvcc -std=c++17 -O3 -arch=sm_75 tests/test_cuda.cpp pavic_gui_2024/cpuProcessor.cpp pavic_gui_2024/CudaProcessor.cu -o teste_cuda.exe
.\teste_cuda.exe
```

## 7. Estado de validação

CPU nativa compilada e testada em Linux com G++; XML do projeto analisado. Não foi possível executar MSBuild, Windows Forms ou nvcc neste ambiente Linux sem GPU/Toolkit. Os testes CUDA estão incluídos, mas não executados. A separação da DLL e a remoção do ponto de entrada manual são mudanças de projeto destinadas a isolar a falha anterior, não uma garantia de que a inicialização Windows foi corrigida. O vídeo/FPS opcional não foi implementado. Não há números de benchmark reais no relatório.
=======
# Trabalhos-de-Programa-o-Paralela
trabalhos de programação paralela
>>>>>>> 964f85472aca074a34409c8f809329a23d003a4d
