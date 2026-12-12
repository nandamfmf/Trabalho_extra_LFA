#include "chomsky.h"
#include "simplificacao.h"

using namespace std;

void isolaTerminais(Gramatica &g, set<string> &usados) {
    map<string, string> varDe;
    vector<string> originais = g.variaveis;

    for (const string &v : originais) {
        for (Corpo &corpo : g.regras[v]) {
            if (corpo.size() < 2)
                continue;
            for (string &s : corpo) {
                if (ehVariavel(s))
                    continue;
                if (!varDe.count(s)) {
                    int pos = 0;
                    while (g.alfabeto[pos] != s[0])
                        pos++;
                    varDe[s] = novaVariavel("T", pos, usados);
                }
                s = varDe[s];
            }
        }
    }

    for (char c : g.alfabeto) {
        auto it = varDe.find(string(1, c));
        if (it == varDe.end())
            continue;
        g.variaveis.push_back(it->second);
        g.adiciona(it->second, Corpo(1, it->first));
    }
}

void binariza(Gramatica &g, set<string> &usados) {
    map<Corpo, string> sufixos;   
    vector<string> originais = g.variaveis;
    int contador = 1;

    for (const string &v : originais) {
        vector<Corpo> corpos = g.regras[v];
        g.regras[v].clear();

        for (const Corpo &corpo : corpos) {
            if (corpo.size() <= 2) {
                g.adiciona(v, corpo);
                continue;
            }

            string atual = v;
            size_t i = 0;
            bool reaproveitou = false;
            while (corpo.size() - i > 2) {
                Corpo resto(corpo.begin() + i + 1, corpo.end());
                auto it = sufixos.find(resto);
                if (it != sufixos.end()) {
                    g.adiciona(atual, {corpo[i], it->second});
                    reaproveitou = true;
                    break;
                }
                string nova = novaVariavel("X", contador, usados);
                sufixos[resto] = nova;
                g.variaveis.push_back(nova);
                g.adiciona(atual, {corpo[i], nova});
                atual = nova;
                i++;
            }
            if (!reaproveitou)
                g.adiciona(atual, {corpo[i], corpo[i + 1]});
        }
    }
}
