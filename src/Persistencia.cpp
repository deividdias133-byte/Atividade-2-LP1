#include "Persistencia.hpp"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "Partida.hpp"
#include "Time.hpp"

namespace {

bool lerInteiro(const std::string& texto, int& valor) {
    std::istringstream fluxo(texto);
    if (!(fluxo >> valor)) {
        return false;
    }
    fluxo >> std::ws;
    return fluxo.eof();
}

bool separarCampos(const std::string& linha, char separador, std::vector<std::string>& campos) {
    campos.clear();
    std::string campo;
    for (std::size_t i = 0; i < linha.size(); ++i) {
        if (linha[i] == separador) {
            campos.push_back(campo);
            campo.clear();
        } else {
            campo += linha[i];
        }
    }
    campos.push_back(campo);
    return true;
}

}

void Persistencia::salvar(const Campeonato& campeonato, const std::string& caminho) {
    std::string temporario = caminho + ".tmp";
    std::ofstream saida(temporario.c_str());
    if (!saida.is_open()) {
        throw std::runtime_error("não foi possível salvar os dados");
    }

    saida << "C;" << (campeonato.comecou() ? 1 : 0) << ";"
          << (campeonato.acabou() ? 1 : 0) << ";"
          << (campeonato.semVencedor() ? 1 : 0) << ";"
          << campeonato.totalPartidas() << ";"
          << campeonato.campeao() << "\n";

    std::vector<Time> times = campeonato.classificacao();
    for (std::size_t i = 0; i < times.size(); ++i) {
        saida << "T;" << times[i].nome() << ";" << times[i].vitorias() << ";"
              << times[i].kills() << "\n";
    }

    std::vector<Partida> partidas = campeonato.resultados();
    for (std::size_t i = 0; i < partidas.size(); ++i) {
        saida << "P;" << partidas[i].timeA() << ";" << partidas[i].timeB() << ";"
              << partidas[i].vencedor() << ";" << partidas[i].killsA() << ";"
              << partidas[i].killsB() << "\n";
    }

    saida.close();
    if (!saida.good()) {
        std::remove(temporario.c_str());
        throw std::runtime_error("não foi possível salvar os dados");
    }
    if (std::rename(temporario.c_str(), caminho.c_str()) != 0) {
        std::remove(temporario.c_str());
        throw std::runtime_error("não foi possível salvar os dados");
    }
}

bool Persistencia::carregar(const std::string& caminho, Campeonato& campeonato) {
    std::ifstream entrada(caminho.c_str());
    if (!entrada.is_open()) {
        return false;
    }

    bool temCabecalho = false;
    bool comecou = false;
    bool acabou = false;
    bool semVencedor = false;
    int totalPartidas = 0;
    std::string campeao;
    std::vector<Time> times;
    std::vector<Partida> partidas;

    std::string linha;
    while (std::getline(entrada, linha)) {
        if (linha.empty()) {
            continue;
        }

        std::vector<std::string> campos;
        separarCampos(linha, ';', campos);
        if (campos.empty()) {
            throw std::runtime_error("arquivo de dados inválido");
        }

        if (campos[0] == "C") {
            if (campos.size() != 6) {
                throw std::runtime_error("arquivo de dados inválido");
            }
            int comecouValor = 0;
            int acabouValor = 0;
            int semVencedorValor = 0;
            if (!lerInteiro(campos[1], comecouValor) || !lerInteiro(campos[2], acabouValor) ||
                !lerInteiro(campos[3], semVencedorValor) || !lerInteiro(campos[4], totalPartidas)) {
                throw std::runtime_error("arquivo de dados inválido");
            }
            comecou = (comecouValor != 0);
            acabou = (acabouValor != 0);
            semVencedor = (semVencedorValor != 0);
            campeao = campos[5];
            temCabecalho = true;
        } else if (campos[0] == "T") {
            if (campos.size() != 4) {
                throw std::runtime_error("arquivo de dados inválido");
            }
            int vitorias = 0;
            int kills = 0;
            if (!lerInteiro(campos[2], vitorias) || !lerInteiro(campos[3], kills)) {
                throw std::runtime_error("arquivo de dados inválido");
            }
            times.push_back(Time(campos[1], vitorias, kills));
        } else if (campos[0] == "P") {
            if (campos.size() != 6) {
                throw std::runtime_error("arquivo de dados inválido");
            }
            int killsA = 0;
            int killsB = 0;
            if (!lerInteiro(campos[4], killsA) || !lerInteiro(campos[5], killsB)) {
                throw std::runtime_error("arquivo de dados inválido");
            }
            partidas.push_back(Partida(campos[1], campos[2], campos[3], killsA, killsB));
        } else {
            throw std::runtime_error("arquivo de dados inválido");
        }
    }

    if (!temCabecalho) {
        throw std::runtime_error("arquivo de dados inválido");
    }

    campeonato.restaurar(comecou, acabou, semVencedor, campeao, totalPartidas, times, partidas);
    return true;
}
