#ifndef PERSISTENCIA_HPP
#define PERSISTENCIA_HPP

#include <string>

#include "Campeonato.hpp"

class Persistencia {
public:
    static void salvar(const Campeonato& campeonato, const std::string& caminho);
    static bool carregar(const std::string& caminho, Campeonato& campeonato);
};

#endif
