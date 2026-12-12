#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
#include "chomsky.h"
#include "escrita.h"
#include "leitura.h"
#include "simplificacao.h"

using namespace std;

static void uso(const char *prog) {
    cerr << "uso: " << prog << " [--verbose] <arquivo_entrada> <arquivo_saida>\n";
}

static void registra(ofstream &log, const string &titulo, const Gramatica &g) {
    if (!log.is_open())
        return;
    log << "== " << titulo << " ==\n";
    escreveGramatica(log, g);
    log << "\n";
}

int main(int argc, char **argv) {
    bool verbose = false;
    vector<string> arquivos;

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--verbose")
            verbose = true;
        else if (arg.compare(0, 2, "--") == 0) {
            cerr << "erro: opcao desconhecida '" << arg << "'\n";
            uso(argv[0]);
            return 1;
        } else
            arquivos.push_back(arg);
    }
    if (arquivos.size() != 2) {
        cerr << "erro: numero de argumentos invalido\n";
        uso(argv[0]);
        return 1;
    }

    try {
        Gramatica g = lerGramatica(arquivos[0]);

        ofstream log;
        if (verbose) {
            log.open((arquivos[1] + ".log").c_str());
            if (!log)
                throw runtime_error("nao foi possivel criar o arquivo de log");
        }
        registra(log, "gramatica lida", g);

        set<string> usados(g.variaveis.begin(), g.variaveis.end());

        removeVazias(g, usados);
        registra(log, "sem producoes vazias", g);

        removeUnitarias(g);
        registra(log, "sem producoes unitarias", g);

        if (!removeInuteis(g))
            cout << "Aviso: a linguagem gerada pela gramatica e vazia.\n";
        registra(log, "sem simbolos inuteis", g);

        isolaTerminais(g, usados);
        registra(log, "terminais isolados", g);

        binariza(g, usados);
        registra(log, "forma normal de Chomsky", g);

        ofstream saida(arquivos[1].c_str());
        if (!saida)
            throw runtime_error("nao foi possivel criar '" + arquivos[1] + "'");
        escreveGramatica(saida, g);
    } catch (const exception &e) {
        cerr << "erro: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
