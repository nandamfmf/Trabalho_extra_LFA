#include "simplificacao.h"

using namespace std;

string novaVariavel(const string &prefixo, int n, set<string> &usados) {
    string nome = prefixo + "_" + to_string(n);
    while (usados.count(nome))
        nome = prefixo + "_" + to_string(++n);
    usados.insert(nome);
    return nome;
}

static set<string> fecho(const Gramatica &g, bool terminaisValem) {
    set<string> marcadas;
    bool mudou = true;
    while (mudou) {
        mudou = false;
        for (const auto &regra : g.regras) {
            if (marcadas.count(regra.first))
                continue;
            for (const Corpo &corpo : regra.second) {
                bool todos = true;
                for (const string &s : corpo) {
                    bool ok = ehVariavel(s) ? marcadas.count(s) > 0 : terminaisValem;
                    if (!ok) {
                        todos = false;
                        break;
                    }
                }
                if (todos) {
                    marcadas.insert(regra.first);
                    mudou = true;
                    break;
                }
            }
        }
    }
    return marcadas;
}

void removeVazias(Gramatica &g, set<string> &usados) {
    set<string> anulaveis = fecho(g, false);
    bool temVazia = anulaveis.count(g.inicial) > 0;

    map<string, vector<Corpo> > antigas;
    antigas.swap(g.regras);

    for (const auto &regra : antigas) {
        for (const Corpo &corpo : regra.second) {
            set<Corpo> parciais;
            parciais.insert(Corpo());
            for (const string &s : corpo) {
                set<Corpo> prox;
                for (Corpo p : parciais) {
                    if (anulaveis.count(s))
                        prox.insert(p);
                    p.push_back(s);
                    prox.insert(p);
                }
                parciais.swap(prox);
            }
            for (const Corpo &p : parciais)
                if (!p.empty())
                    g.adiciona(regra.first, p);
        }
    }

    if (!temVazia)
        return;

    bool inicialNaDireita = false;
    for (const auto &regra : g.regras)
        for (const Corpo &corpo : regra.second)
            for (const string &s : corpo)
                if (s == g.inicial)
                    inicialNaDireita = true;

    if (inicialNaDireita) {
        string novo = novaVariavel(g.inicial.substr(0, 1), 1, usados);
        g.adiciona(novo, Corpo(1, g.inicial));
        g.variaveis.insert(g.variaveis.begin(), novo);
        g.inicial = novo;
    }
    g.adiciona(g.inicial, Corpo());
}

static bool ehUnitaria(const Corpo &c) {
    return c.size() == 1 && ehVariavel(c[0]);
}

void removeUnitarias(Gramatica &g) {
    map<string, vector<Corpo> > antigas;
    antigas.swap(g.regras);

    for (const string &a : g.variaveis) {
        vector<string> fila(1, a);
        set<string> visitadas;
        visitadas.insert(a);

        for (size_t i = 0; i < fila.size(); i++) {
            auto it = antigas.find(fila[i]);
            if (it == antigas.end())
                continue;
            for (const Corpo &corpo : it->second) {
                if (!ehUnitaria(corpo))
                    g.adiciona(a, corpo);
                else if (visitadas.insert(corpo[0]).second)
                    fila.push_back(corpo[0]);
            }
        }
    }
}

static void filtra(Gramatica &g, const set<string> &manter) {
    Gramatica nova;
    for (const string &v : g.variaveis) {
        if (!manter.count(v))
            continue;
        nova.variaveis.push_back(v);
        for (const Corpo &corpo : g.regras[v]) {
            bool ok = true;
            for (const string &s : corpo)
                if (ehVariavel(s) && !manter.count(s))
                    ok = false;
            if (ok)
                nova.adiciona(v, corpo);
        }
    }
    g.variaveis = nova.variaveis;
    g.regras = nova.regras;
}

bool removeInuteis(Gramatica &g) {
    set<string> produtivas = fecho(g, true);
    if (!produtivas.count(g.inicial)) {
        g.variaveis.assign(1, g.inicial);
        g.regras.clear();
        return false;
    }
    filtra(g, produtivas);

    vector<string> fila(1, g.inicial);
    set<string> alcancadas;
    alcancadas.insert(g.inicial);
    for (size_t i = 0; i < fila.size(); i++)
        for (const Corpo &corpo : g.regras[fila[i]])
            for (const string &s : corpo)
                if (ehVariavel(s) && alcancadas.insert(s).second)
                    fila.push_back(s);
    filtra(g, alcancadas);
    return true;
}
