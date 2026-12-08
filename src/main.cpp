#include <exception>
#include <iostream>

#include "Campeonato.hpp"
#include "Interface.hpp"
#include "Persistencia.hpp"

int main() {
    Campeonato campeonato;
    try {
        Persistencia::carregar("dados.txt", campeonato);
    } catch (const std::exception& e) {
        std::cout << "erro: " << e.what() << std::endl;
    }

    Interface interface;
    interface.executar(campeonato);

    try {
        Persistencia::salvar(campeonato, "dados.txt");
    } catch (const std::exception& e) {
        std::cout << "erro: " << e.what() << std::endl;
    }
    return 0;
}
