# Projeto final — Programação Paralela

## Objetivo
Comparar processamento de imagens em CPU sequencial, CPU multi-thread e GPU CUDA, com visualização e temporizadores separados.

## Método
A imagem é convertida para BGRA de 32 bits. Os filtros sépia, negativo, cinza e blur 3×3 têm implementações CPU e CUDA independentes, utilizando os mesmos coeficientes inteiros. No processamento paralelo CPU, cada thread recebe uma faixa de linhas sem sobreposição de escrita. Na GPU, uma grade bidimensional de blocos 16×16 distribui pixels entre threads. O canal alfa é mantido. O pipeline usa a sequência cinza → negativo → blur em cada backend.

## Protocolo experimental
1. Escolher as mesmas imagens para os três modos.
2. Compilar Release x64; registrar CPU, GPU, driver, Toolkit, MSVC e número de threads.
3. Usar cinco repetições após um aquecimento, ou mais se a variância for alta.
4. Comparar tempos médios e validar igualdade dos pixels.
5. Calcular speedup (T_single / T_multi ou T_single / T_CUDA_total). Não confundir o tempo total CUDA com o tempo isolado do kernel.
6. Exportar CSV e inserir as medidas obtidas.

## Resultados (preencher após execução)

| Imagem | Filtro | CPU single (ms) | CPU multi (ms) | CUDA total (ms) | Kernel (ms) | Speedup multi | Speedup CUDA |
|---|---|---|---|---|---|---|---|
| | | | | | | | |

## Discussão esperada
Imagens pequenas podem favorecer CPU devido ao custo de criação de threads e transferências/alocações CUDA. Imagens maiores e operações de vizinhança podem se beneficiar mais do paralelismo. A conclusão deve ser baseada nos resultados medidos, não em uma suposição de vantagem da GPU.

## Validação e limitações
Testes CPU executados em Linux, incluindo valores conhecidos, bordas, alfa, dimensões ímpares, múltiplas threads e pipeline. Execução Windows e GPU pendentes de validação. Vídeo/FPS opcional não implementado. Interface reconstruída com controles explícitos e ações principais do projeto-base; não é o formulário original integral. A DLL CUDA está isolada da inicialização do formulário.
