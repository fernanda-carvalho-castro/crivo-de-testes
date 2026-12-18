// Detector de exemplo para o crivo de testes.
//
// Lê um arquivo .dat com amostras numéricas (uma por linha) e decide:
//   exit 0 (TRUE)  -> existe pelo menos uma amostra >= limiar
//   exit 1 (FALSE) -> nenhuma amostra atinge o limiar
//   exit 2         -> erro de uso ou de leitura do arquivo
//
// Uso:
//   detetor <faixa_min> <faixa_max> <limiar> <janela> <amostras> <arquivo.dat>
//
// Os parâmetros faixa_min, faixa_max, janela e amostras fazem parte da
// interface ilustrativa; a decisão usa o limiar. Amostras fora da faixa
// [faixa_min, faixa_max] são ignoradas.

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc != 7)
    {
        std::cerr << "Uso: detetor <faixa_min> <faixa_max> <limiar> <janela> <amostras> <arquivo.dat>\n";
        return 2;
    }

    const double faixaMin = std::stod(argv[1]);
    const double faixaMax = std::stod(argv[2]);
    const double limiar = std::stod(argv[3]);
    // argv[4] (janela) e argv[5] (amostras): parâmetros ilustrativos da interface.
    const std::string caminho = argv[6];

    std::ifstream arquivo(caminho);
    if (!arquivo)
    {
        std::cerr << "Nao foi possivel abrir: " << caminho << "\n";
        return 2;
    }

    double amostra;
    bool detectou = false;
    while (arquivo >> amostra)
    {
        if (amostra < faixaMin || amostra > faixaMax)
        {
            continue; // fora da faixa de interesse
        }
        if (amostra >= limiar)
        {
            detectou = true;
            break;
        }
    }

    return detectou ? 0 : 1;
}
