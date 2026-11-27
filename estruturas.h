#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#include <stdio.h>
#include <iostream>
#include <cstring>
#include <fstream>
#include <string>
using namespace std;

typedef struct codigo // para guardar as linhas do codigo
{
    int operador; // opcode
    int op1; // operando 1
    int op2; // operando 2
    int op3; // operando 3
} codigo;

typedef struct regra_instrucao // para dicionario
{
    char nome[10];
    int opcode;
    int num_operandos;
} regra_instrucao;

typedef struct simbolo // para tabela de simbolos - variaveis e labels
{
    char nome[20];
    int endereco;
    int tipo;
    bool is_public; // true para as variaveis .byte 4 GLOBAL
} simbolo;

typedef struct simbolo_externo // TABELA para guardar as variaveis externas que serão usadas para preencher nosso codigo
{
    char nome [20];
    int endereco_de_uso;
}simbolo_externo;

#endif
