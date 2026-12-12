#include "escrita.h"

using namespace std;

void escreveGramatica(ostream &out, const Gramatica &g) {
    vector<string> ordem(1, g.inicial);
    for (const string &v : g.variaveis)
        if (v != g.inicial)
            ordem.push_back(v);

    out << "Var = {";
    for (size_t i = 0; i < ordem.size(); i++)
        out << (i ? ", " : "") << ordem[i];
    out << "}\nAlf = {";
    for (size_t i = 0; i < g.alfabeto.size(); i++)
        out << (i ? ", " : "") << g.alfabeto[i];
    out << "}\ninicial: " << g.inicial << "\nRegras: {\n";

    for (const string &v : ordem) {
        auto it = g.regras.find(v);
        if (it == g.regras.end() || it->second.empty())
            continue;
        out << v << " -> ";
        for (size_t i = 0; i < it->second.size(); i++) {
            const Corpo &corpo = it->second[i];
            if (i)
                out << " | ";
            if (corpo.empty())
                out << "lambda";
            for (const string &s : corpo)
                out << s;
        }
        out << "\n";
    }
    out << "}\n";
}
