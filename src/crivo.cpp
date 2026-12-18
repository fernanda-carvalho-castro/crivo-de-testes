// Crivo de testes: executa um programa detector sobre todos os arquivos
// .dat da pasta atual, interpreta o código de saída de cada execução
// (0 = TRUE | 1 = FALSE) e imprime um relatório com totais e porcentagens.
//
// Versão de portfólio: o detector é um programa de exemplo incluído neste
// repositório (tools/detector_exemplo.cpp), e os arquivos .dat são amostras
// sintéticas (dados/). Os parâmetros abaixo são ilustrativos.

#include <iostream>
#include <cstdio>
#include <array>
#include <string>
#include <filesystem>
#include <sys/wait.h>
#include <gtest/gtest.h>
#include <iomanip>
#include <map>

using namespace std;
namespace fs = std::filesystem;

// Parâmetros passados ao detector (exemplo): faixa mínima, faixa máxima,
// limiar de detecção, janela de análise e número de amostras.
constexpr int kFaixaMinima = 0;
constexpr int kFaixaMaxima = 2600;
constexpr int kLimiar = 110;
constexpr int kJanela = 220;
constexpr int kAmostras = 1024;

// Resultados esperados para as amostras conhecidas (regressão).
// Arquivos fora desta tabela entram apenas no relatório, sem verificação.
const map<string, string> kResultadosEsperados = {
    {"sinal_forte.dat", "TRUE"},
    {"pico.dat", "TRUE"},
    {"sinal_fraco.dat", "FALSE"},
    {"ruido.dat", "FALSE"},
};

struct ResultadoExecucao
{
    int exitCode = -1;
    bool terminouNormal = false;
};

// Executa o detetor e extrai o exit code real (0 = TRUE | 1 = FALSE)
ResultadoExecucao executarDetetor(const string& comando)
{
    ResultadoExecucao res;
    array<char, 512> buffer;

    FILE* pipe = popen(comando.c_str(), "r");
    if(!pipe)
    {
        return res;
    }

    // Consome a saída (mesmo que vazia) para o pipe fechar corretamente
    while(fgets(buffer.data(), buffer.size(), pipe) != nullptr) {}

    int status = pclose(pipe);

    if(WIFEXITED(status))
    {
        res.exitCode = WEXITSTATUS(status);
        res.terminouNormal = true;
    }

    return res;
}

TEST(CrivoTest, VerificarResultado)
{
    int totalArquivos = 0;
    int quantidadeTrue = 0;
    int quantidadeFalse = 0;
    int quantidadeIndefinido = 0;

    cout << "\n===================== CRIVO =====================\n";

    for(const auto& entry : fs::directory_iterator("./"))
    {
        if(!entry.is_regular_file() || entry.path().extension() != ".dat")
        {
            continue;
        }

        string caminho = entry.path().string();
        string nomeArquivo = entry.path().filename().string();
        totalArquivos++;

        string comando = "./detetor " + to_string(kFaixaMinima) + " "
                       + to_string(kFaixaMaxima) + " " + to_string(kLimiar) + " "
                       + to_string(kJanela) + " " + to_string(kAmostras)
                       + " \"" + caminho + "\" 2>&1";
        ResultadoExecucao resultado = executarDetetor(comando);

        string resultadoTexto = "INDEFINIDO";
        if(resultado.terminouNormal)
        {
            if(resultado.exitCode == 0)
            {
                quantidadeTrue++;
                resultadoTexto = "TRUE";
            }
            else if(resultado.exitCode == 1)
            {
                quantidadeFalse++;
                resultadoTexto = "FALSE";
            }
        }
        if(resultadoTexto == "INDEFINIDO")
        {
            quantidadeIndefinido++;
        }

        cout << left << setw(35) << nomeArquivo
             << " -> " << resultadoTexto << endl;

        // Regressão: amostras conhecidas precisam manter o resultado esperado
        auto esperado = kResultadosEsperados.find(nomeArquivo);
        if(esperado != kResultadosEsperados.end())
        {
            EXPECT_EQ(resultadoTexto, esperado->second)
                << "Resultado inesperado para " << nomeArquivo;
        }
    }

    cout << "==================================================\n";
    cout << "Total de arquivos .dat processados: " << totalArquivos << endl;
    cout << "Total True : " << quantidadeTrue << endl;
    cout << "Total False: " << quantidadeFalse << endl;
    cout << "Total Indefinido: " << quantidadeIndefinido << endl;

    if(totalArquivos > 0)
    {
        double pctTrue = (static_cast<double>(quantidadeTrue) / totalArquivos) * 100;
        double pctFalse = (static_cast<double>(quantidadeFalse) / totalArquivos) * 100;
        double pctIndefinido = (static_cast<double>(quantidadeIndefinido) / totalArquivos) * 100;

        cout << fixed << setprecision(1);
        cout << "Porcentagem True : " << pctTrue << "%" << endl;
        cout << "Porcentagem False: " << pctFalse << "%" << endl;
        cout << "Porcentagem Indefinido: " << pctIndefinido << "%" << endl;
    }

    cout << "==================================================\n" << endl;

    EXPECT_GT(totalArquivos, 0) << "Nenhum arquivo .dat foi encontrado na pasta.";
}
