#include <exception>
#include <iostream>

#include "Campeonato.hpp"
#include "Interface.hpp"
#include "Persistencia.hpp"

int main() {
    Campeonato campeonato;
    bool podeSalvar = true;
    try {
        Persistencia::carregar("dados.txt", campeonato);
    } catch (const std::exception& e) {
        std::cout << "erro: " << e.what() << std::endl;
        podeSalvar = false;
    }

    Interface interface;
    interface.executar(campeonato);

    if (podeSalvar) {
        try {
            Persistencia::salvar(campeonato, "dados.txt");
        } catch (const std::exception& e) {
            std::cout << "erro: " << e.what() << std::endl;
        }
    } else {
        std::cout << "aviso: dados não foram salvos para preservar o arquivo original" << std::endl;
    }
    return 0;
}
