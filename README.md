# 🔍 Crivo de Testes em C++

Crivo de testes automatizado em C++ com **GoogleTest**: ele varre os arquivos `.dat` de uma pasta, executa um programa detector sobre cada um, interpreta o código de saída de cada execução (**0 = TRUE**, **1 = FALSE**) e imprime um relatório com totais e porcentagens. Amostras conhecidas têm resultado esperado registrado, então o crivo também funciona como **teste de regressão**: se algum resultado mudar, o teste falha.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![GoogleTest](https://img.shields.io/badge/GoogleTest-4285F4?style=for-the-badge&logo=google&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)

## Como funciona

1. O crivo (`src/crivo.cpp`) lista os arquivos `.dat` da pasta atual com `std::filesystem`.
2. Para cada arquivo, executa `./detetor` via `popen` e extrai o código de saída real com `WIFEXITED`/`WEXITSTATUS`.
3. Classifica o resultado como TRUE, FALSE ou INDEFINIDO e acumula os totais.
4. Confere os resultados das amostras conhecidas contra a tabela de resultados esperados (`EXPECT_EQ`).
5. Imprime o relatório final com totais e porcentagens.

O detector incluído (`tools/detector_exemplo.cpp`) é um programa de exemplo: ele lê amostras numéricas do arquivo `.dat` e retorna TRUE se alguma amostra dentro da faixa atingir o limiar de detecção.

## Como compilar e rodar

Requisitos: compilador C++17 e CMake 3.14+ (o GoogleTest é baixado automaticamente).

```bash
cmake -S . -B build
cmake --build build
cd build && ctest --output-on-failure
```

## Saída de exemplo

```
===================== CRIVO =====================
sinal_forte.dat                     -> TRUE
pico.dat                            -> TRUE
sinal_fraco.dat                     -> FALSE
ruido.dat                           -> FALSE
==================================================
Total de arquivos .dat processados: 4
Total True : 2
Total False: 2
Total Indefinido: 0
Porcentagem True : 50.0%
Porcentagem False: 50.0%
Porcentagem Indefinido: 0.0%
==================================================
```

## Estrutura

```
crivo-de-testes/
├── src/crivo.cpp               # o crivo (GoogleTest)
├── tools/detector_exemplo.cpp  # detector de exemplo
├── dados/                      # amostras .dat sintéticas
└── CMakeLists.txt              # build + registro do teste no CTest
```

## O que este projeto demonstra

- Testes automatizados em C++ com GoogleTest e CTest
- Execução de processos externos e leitura correta de códigos de saída (`popen`, `WEXITSTATUS`)
- Varredura de diretórios com `std::filesystem`
- Teste de regressão com resultados esperados por amostra
- Relatórios de execução com totais e porcentagens

---

*Projeto pessoal de portfólio. Os dados são sintéticos e o detector é um programa de exemplo.*
