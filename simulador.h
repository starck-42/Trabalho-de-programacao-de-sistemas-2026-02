#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "estruturas.h"

// Protótipos das funções do simulador
bool carregar_executavel(const char *arq_entrada, codigo mem_codigo[], int &total_instrucoes);
void executar_maquina(codigo mem_codigo[], int mem_data[]);

#endif
