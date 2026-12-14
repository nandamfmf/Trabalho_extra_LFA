Conversor de GLC para a Forma Normal de Chomsky
Disciplina: Linguagens Formais e Automatos
Alunas: Maria Fernanda Magalhaes e Nalanda Eduarda Alves da Silva

Compilacao (Linux, g++ com suporte a C++11), na raiz do projeto

    make

ou, sem o make:

    g++ -std=c++11 -O2 -o forma_normal src/*.cpp

Execucao

    ./forma_normal [--verbose] <arquivo_entrada> <arquivo_saida>

Com --verbose, a gramatica obtida apos cada etapa e gravada em
<arquivo_saida>.log.

Exemplo

    ./forma_normal --verbose testes/1_vazias.txt saida.txt

Organizacao

    src/gramatica.h       estrutura de dados
    src/leitura.*         leitura e validacao
    src/simplificacao.*   producoes vazias, unitarias e simbolos inuteis
    src/chomsky.*         conversao para a FNC
    src/escrita.*         escrita da gramatica
    src/main.cpp          argumentos, log e sequencia das etapas
