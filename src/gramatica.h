#ifndef GRAMATICA_H
#define GRAMATICA_H

#include <cctype>
#include <map>
#include <string>
#include <vector>

typedef std::vector<std::string> Corpo;   

struct Gramatica {
    std::vector<std::string> variaveis;
    std::vector<char> alfabeto;
    std::string inicial;
    std::map<std::string, std::vector<Corpo> > regras;

    // nao deixa inserir producao repetida
    void adiciona(const std::string &var, const Corpo &corpo) {
        std::vector<Corpo> &lista = regras[var];
        for (size_t i = 0; i < lista.size(); i++)
            if (lista[i] == corpo)
                return;
        lista.push_back(corpo);
    }
};

inline bool ehVariavel(const std::string &s) {
    return !s.empty() && std::isupper((unsigned char) s[0]);
}

#endif
