#ifndef CHOMSKY_H
#define CHOMSKY_H

#include <set>
#include <string>
#include "gramatica.h"

// Troca terminais por variaveis nos corpos com 2 ou mais simbolos
void isolaTerminais(Gramatica &g, std::set<std::string> &usados);

// Quebra os corpos com mais de 2 variaveis
void binariza(Gramatica &g, std::set<std::string> &usados);

#endif
