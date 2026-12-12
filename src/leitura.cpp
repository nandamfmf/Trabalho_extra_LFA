#include "leitura.h"

#include <fstream>
#include <set>
#include <stdexcept>

using namespace std;

namespace {

struct Linha {
    int numero;
    string texto;
};

void erro(int numero, const string &msg) {
    throw runtime_error("linha " + to_string(numero) + ": " + msg);
}

string apara(const string &s) {
    size_t ini = s.find_first_not_of(" \t\r\n");
    if (ini == string::npos)
        return "";
    size_t fim = s.find_last_not_of(" \t\r\n");
    return s.substr(ini, fim - ini + 1);
}

string semEspacos(const string &s) {
    string r;
    for (size_t i = 0; i < s.size(); i++)
        if (!isspace((unsigned char) s[i]))
            r += s[i];
    return r;
}

// confere se a linha comeca com "chave sep" e devolve o resto
string depoisDe(const Linha &l, const string &chave, char sep) {
    if (l.texto.compare(0, chave.size(), chave) != 0)
        erro(l.numero, "esperado '" + chave + "'");
    string resto = apara(l.texto.substr(chave.size()));
    if (resto.empty() || resto[0] != sep)
        erro(l.numero, "esperado '" + string(1, sep) + "' depois de '" + chave + "'");
    return apara(resto.substr(1));
}

// Tenta ler uma variavel a partir de pos. Devolve "" se nao houver.
string leVariavel(const string &s, size_t &pos) {
    if (pos >= s.size() || !isupper((unsigned char) s[pos]))
        return "";
    size_t ini = pos++;
    if (pos + 1 < s.size() && s[pos] == '_' && isdigit((unsigned char) s[pos + 1])) {
        pos++;
        while (pos < s.size() && isdigit((unsigned char) s[pos]))
            pos++;
    }
    return s.substr(ini, pos - ini);
}

void leVariaveis(const Linha &l, Gramatica &g) {
    string s = semEspacos(depoisDe(l, "Var", '='));
    if (s.size() < 2 || s[0] != '{' || s[s.size() - 1] != '}')
        erro(l.numero, "o conjunto Var deve estar entre chaves");

    set<string> vistas;
    size_t pos = 1;
    while (pos < s.size() - 1) {
        string v = leVariavel(s, pos);
        if (v.empty())
            erro(l.numero, "nome de variavel invalido em Var");
        if (vistas.insert(v).second)
            g.variaveis.push_back(v);

        if (pos == s.size() - 1)
            break;
        if (s[pos] != ',' || pos + 1 == s.size() - 1)
            erro(l.numero, "lista de variaveis mal formada");
        pos++;
    }
}

// Lido caractere por caractere porque ',', '{' e '}' tambem podem ser terminais.
void leAlfabeto(const Linha &l, Gramatica &g) {
    string s = semEspacos(depoisDe(l, "Alf", '='));
    if (s.size() < 2 || s[0] != '{' || s[s.size() - 1] != '}')
        erro(l.numero, "o conjunto Alf deve estar entre chaves");
    if (s == "{}")
        return;

    set<char> vistos;
    size_t pos = 1;
    while (true) {
        if (pos + 1 >= s.size())
            erro(l.numero, "lista de terminais mal formada");

        char c = s[pos++];
        if (isupper((unsigned char) c))
            erro(l.numero, string("'") + c + "' e letra maiuscula e nao pode ser terminal");
        if (c == '_' || c == '|')
            erro(l.numero, string("'") + c + "' nao pode ser terminal");
        if ((unsigned char) c > 127)
            erro(l.numero, "apenas terminais ASCII sao aceitos");
        if (vistos.insert(c).second)
            g.alfabeto.push_back(c);

        if (pos == s.size() - 1)
            break;
        if (s[pos] != ',')
            erro(l.numero, "cada terminal deve ter um unico caractere, separados por virgula");
        pos++;
    }
}

Corpo leCorpo(const string &alt, int numero, const set<string> &vars, const set<char> &alf) {
    Corpo corpo;
    if (alt.empty())
        erro(numero, "alternativa vazia (use lambda para a palavra vazia)");
    if (alt == "lambda")
        return corpo;

    size_t pos = 0;
    while (pos < alt.size()) {
        string v = leVariavel(alt, pos);
        if (!v.empty()) {
            if (!vars.count(v))
                erro(numero, "variavel '" + v + "' nao pertence a Var");
            corpo.push_back(v);
        } else {
            char c = alt[pos++];
            if (!alf.count(c))
                erro(numero, string("simbolo '") + c + "' nao pertence a Var nem a Alf");
            corpo.push_back(string(1, c));
        }
    }
    return corpo;
}

void leRegra(const Linha &l, Gramatica &g, const set<string> &vars, const set<char> &alf) {
    size_t seta = l.texto.find("->");
    if (seta == string::npos)
        erro(l.numero, "regra mal formada, falta '->'");

    string esq = semEspacos(l.texto.substr(0, seta));
    size_t pos = 0;
    string var = leVariavel(esq, pos);
    if (var.empty() || pos != esq.size())
        erro(l.numero, "o lado esquerdo deve ser uma unica variavel");
    if (!vars.count(var))
        erro(l.numero, "variavel '" + var + "' nao pertence a Var");

    string dir = semEspacos(l.texto.substr(seta + 2));
    size_t ini = 0;
    while (true) {
        size_t barra = dir.find('|', ini);
        size_t tam = (barra == string::npos) ? string::npos : barra - ini;
        g.adiciona(var, leCorpo(dir.substr(ini, tam), l.numero, vars, alf));
        if (barra == string::npos)
            break;
        ini = barra + 1;
    }
}

} 

Gramatica lerGramatica(const string &caminho) {
    ifstream arq(caminho.c_str());
    if (!arq)
        throw runtime_error("nao foi possivel abrir o arquivo '" + caminho + "'");

    vector<Linha> linhas;
    string texto;
    for (int n = 1; getline(arq, texto); n++) {
        texto = apara(texto);
        if (!texto.empty())
            linhas.push_back({n, texto});
    }
    if (linhas.size() < 4)
        throw runtime_error("arquivo incompleto: esperado Var, Alf, inicial e Regras");

    Gramatica g;
    leVariaveis(linhas[0], g);
    leAlfabeto(linhas[1], g);

    set<string> vars(g.variaveis.begin(), g.variaveis.end());
    set<char> alf(g.alfabeto.begin(), g.alfabeto.end());

    // com a convencao de nomes isso nao deveria acontecer, mas o enunciado pede
    for (char c : alf)
        if (vars.count(string(1, c)))
            throw runtime_error("Var e Alf tem intersecao nao vazia");

    g.inicial = semEspacos(depoisDe(linhas[2], "inicial", ':'));
    if (!vars.count(g.inicial))
        erro(linhas[2].numero, "simbolo inicial '" + g.inicial + "' nao declarado em Var");

    string abre = semEspacos(depoisDe(linhas[3], "Regras", ':'));
    size_t i = 4;
    if (abre.empty() && i < linhas.size())
        abre = semEspacos(linhas[i++].texto);

    bool fechou = (abre == "{}");
    if (!fechou) {
        if (abre != "{")
            erro(linhas[3].numero, "esperado '{' depois de 'Regras:'");
        while (i < linhas.size() && !fechou) {
            if (linhas[i].texto == "}")
                fechou = true;
            else
                leRegra(linhas[i], g, vars, alf);
            i++;
        }
    }
    if (!fechou)
        throw runtime_error("falta a chave '}' no final das regras");
    if (i < linhas.size())
        erro(linhas[i].numero, "conteudo depois do fim das regras");

    return g;
}
