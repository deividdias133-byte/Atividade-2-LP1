#include "Campeonato.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

Campeonato::Campeonato() : comecou_(false), acabou_(false), totalPartidas_(0) {
}

void Campeonato::cadastrarTime(std::string nome) {
    if (nome.empty() || nome.find(';') != std::string::npos) {
        throw std::invalid_argument("nome de time inválido: não pode ser vazio nem conter ';'");
    }
    if (comecou_) {
        throw std::invalid_argument("o campeonato já começou");
    }
    if (times_.count(nome) > 0) {
        throw std::invalid_argument("já existe um time com esse nome");
    }
    times_.insert(std::make_pair(nome, Time(nome)));
}

void Campeonato::apagarTime(std::string nome) {
    if (comecou_) {
        throw std::invalid_argument("o campeonato já começou");
    }
    std::map<std::string, Time>::iterator it = times_.find(nome);
    if (it == times_.end()) {
        throw std::invalid_argument("time não existe");
    }
    times_.erase(it);
}

void Campeonato::comecar() {
    int quantidade = static_cast<int>(times_.size());
    if (quantidade < 4 || quantidade > 10 || quantidade % 2 != 0) {
        throw std::invalid_argument("o campeonato precisa de 4 a 10 times, em número par");
    }
    comecou_ = true;
    totalPartidas_ = quantidade * (quantidade - 1) / 2;
}

bool Campeonato::timeExiste(std::string nome) const {
    return times_.count(nome) > 0;
}

void Campeonato::registrarResultado(std::string a, std::string b, std::string vencedor, int killsA, int killsB) {
    if (!comecou_) {
        throw std::invalid_argument("o campeonato ainda não começou");
    }
    if (acabou_) {
        throw std::invalid_argument("o campeonato já acabou");
    }
    if (a == b) {
        throw std::invalid_argument("um time não pode jogar contra si mesmo");
    }
    if (!timeExiste(a) || !timeExiste(b)) {
        throw std::invalid_argument("time não existe");
    }
    if (vencedor != a && vencedor != b) {
        throw std::invalid_argument("o vencedor deve ser um dos dois times");
    }
    if (killsA < 0 || killsB < 0) {
        throw std::invalid_argument("as kills não podem ser negativas");
    }
    if (killsA == killsB) {
        throw std::invalid_argument("a partida não pode terminar empatada");
    }

    std::string chave;
    if (a < b) {
        chave = a + "|" + b;
    } else {
        chave = b + "|" + a;
    }
    if (confrontos_.count(chave) > 0) {
        throw std::invalid_argument("esse confronto já aconteceu");
    }

    std::map<std::string, Time>::iterator itA = times_.find(a);
    std::map<std::string, Time>::iterator itB = times_.find(b);
    itA->second.registraJogo(vencedor == a, killsA);
    itB->second.registraJogo(vencedor == b, killsB);

    partidas_.push_back(Partida(a, b, vencedor, killsA, killsB));
    confrontos_.insert(chave);

    if (static_cast<int>(partidas_.size()) == totalPartidas_) {
        acabou_ = true;
    }
}

bool Campeonato::comecou() const {
    return comecou_;
}

bool Campeonato::acabou() const {
    return acabou_;
}

std::vector<Time> Campeonato::classificacao() const {
    std::vector<Time> tabela;
    std::map<std::string, Time>::const_iterator it;
    for (it = times_.begin(); it != times_.end(); ++it) {
        tabela.push_back(it->second);
    }
    std::sort(tabela.begin(), tabela.end());
    return tabela;
}

std::vector<Partida> Campeonato::resultados() const {
    return partidas_;
}

int Campeonato::quantidadeNoPrimeiroLugar() const {
    std::vector<Time> tabela = classificacao();
    if (tabela.empty()) {
        return 0;
    }
    int quantidade = 0;
    for (std::size_t i = 0; i < tabela.size(); ++i) {
        if (tabela[i] == tabela[0]) {
            ++quantidade;
        }
    }
    return quantidade;
}

bool Campeonato::precisaDesempate() const {
    if (!acabou_ || !campeao_.empty()) {
        return false;
    }
    return quantidadeNoPrimeiroLugar() == 2;
}

void Campeonato::registrarDesempate(std::string vencedor) {
    if (!acabou_) {
        throw std::invalid_argument("o campeonato ainda não acabou");
    }
    if (encerradoSemVencedor()) {
        throw std::invalid_argument("campeonato encerrado sem vencedor");
    }
    if (!precisaDesempate()) {
        throw std::invalid_argument("não há desempate pendente");
    }
    std::vector<Time> tabela = classificacao();
    if (tabela[0].nome() != vencedor && tabela[1].nome() != vencedor) {
        throw std::invalid_argument("o vencedor deve ser um dos times empatados");
    }
    campeao_ = vencedor;
}

bool Campeonato::encerradoSemVencedor() const {
    if (!acabou_ || !campeao_.empty()) {
        return false;
    }
    return quantidadeNoPrimeiroLugar() >= 3;
}

std::string Campeonato::campeao() const {
    if (!acabou_) {
        return "";
    }
    if (!campeao_.empty()) {
        return campeao_;
    }
    if (quantidadeNoPrimeiroLugar() != 1) {
        return "";
    }
    std::vector<Time> tabela = classificacao();
    return tabela[0].nome();
}

void Campeonato::encerrar() {
    times_.clear();
    partidas_.clear();
    confrontos_.clear();
    comecou_ = false;
    acabou_ = false;
    totalPartidas_ = 0;
    campeao_.clear();
}

int Campeonato::totalPartidas() const {
    return totalPartidas_;
}

bool Campeonato::semVencedor() const {
    return encerradoSemVencedor();
}

void Campeonato::restaurar(bool comecou, bool acabou, bool semVencedor, const std::string& campeao,
                           int totalPartidas, const std::vector<Time>& times,
                           const std::vector<Partida>& partidas) {
    times_.clear();
    partidas_.clear();
    confrontos_.clear();
    comecou_ = comecou;
    acabou_ = acabou;
    totalPartidas_ = totalPartidas;
    campeao_.clear();

    for (std::size_t i = 0; i < times.size(); ++i) {
        times_.insert(std::make_pair(times[i].nome(), times[i]));
    }

    for (std::size_t i = 0; i < partidas.size(); ++i) {
        partidas_.push_back(partidas[i]);
        std::string a = partidas[i].timeA();
        std::string b = partidas[i].timeB();
        std::string chave;
        if (a < b) {
            chave = a + "|" + b;
        } else {
            chave = b + "|" + a;
        }
        confrontos_.insert(chave);
    }

    if (semVencedor) {
        campeao_.clear();
    } else {
        campeao_ = campeao;
    }
}
