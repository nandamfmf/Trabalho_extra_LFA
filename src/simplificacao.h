#ifndef SIMPLIFICACAO_H
#define SIMPLIFICACAO_H

#include <set>
#include <string>
#include "gramatica.h"

// Devolve um nome prefixo_n que ainda nao esta em usados (e ja o reserva).
std::string novaVariavel(const std::string &prefixo, int n, std::set<std::string> &usados);

// Remove as producoes lambda. Se lambda pertence a linguagem, o simbolo inicial
// (possivelmente um novo) fica com a unica producao lambda.
void removeVazias(Gramatica &g, std::set<std::string> &usados);

void removeUnitarias(Gramatica &g);

// Retorna false se a linguagem gerada for vazia.
bool removeInuteis(Gramatica &g);

#endif
