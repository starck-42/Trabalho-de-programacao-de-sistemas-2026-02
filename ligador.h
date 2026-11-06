#ifndef LIGADOR_H
#define LIGADOR_H

# include "estruturas.h"

bool passo_1_ligador(int total_arquivos, char *arquivos_obj[], simbolo tabela_global[], int &total_global, int base_codigo[], int base_dados[]);
bool passo_2_ligador(int total_arquivos, char *arquivos_obj[], simbolo tabela_global[], int total_global, int base_codigo[], int base_dados[], const char * arq_executavel_final);
#endif