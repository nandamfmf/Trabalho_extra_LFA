Conversor de GLC para a Forma Normal de Chomsky
DIM0606 - Linguagens Formais e Automatos

Compilacao (Linux, g++ com suporte a C++11)

    make

ou, sem o make:

    g++ -std=c++11 -O2 -o forma_normal src/*.cpp

Execucao

    ./forma_normal [--verbose] <arquivo_entrada> <arquivo_saida>

Com --verbose, a gramatica obtida apos cada etapa e gravada em
<arquivo_saida>.log.

Exemplo

    ./forma_normal --verbose testes/02_vazias.txt saida.txt

Organizacao

    src/gramatica.h       estrutura de dados
    src/leitura.*         leitura e validacao
    src/simplificacao.*   producoes vazias, unitarias e simbolos inuteis
    src/chomsky.*         conversao para a FNC
    src/escrita.*         escrita da gramatica
    src/main.cpp          argumentos, log e sequencia das etapas

Testes (cada NN_nome.txt tem a saida em NN_nome_saida.txt)

    01_basico             exemplo do enunciado
    02_vazias             producoes vazias, lambda na linguagem
    03_unitarias          gramatica de expressoes aritmeticas
    04_inuteis            simbolos improdutivos e inalcancaveis
    05_linguagem_vazia    L(G) vazia
    06_nomes_repetidos    a entrada ja usa nomes como S_1, X_1 e T_0
