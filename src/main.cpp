#include "Campeonato.hpp"
#include "Interface.hpp"
#include "Persistencia.hpp"

int main() {
    Campeonato campeonato;
    Persistencia::carregar("dados.txt", campeonato);
    Interface interface;
    interface.executar(campeonato);
    Persistencia::salvar(campeonato, "dados.txt");
    return 0;
}
