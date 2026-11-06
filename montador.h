#ifndef MONTADOR_H
#define MONTADOR_H

#include "estruturas.h"

// Protótipos das funções das passagens
bool limpar_linha(char *linha);
int  buscar_instrucao(const char *nome, regra_instrucao dicionario[]);
bool simbolo_existe(const char* nome, simbolo tabela_simbolos[], int total_simbolos);
int traduzir_operando(const char *token, simbolo tabela_simbolos[], int total_simbolos, simbolo_externo tabela_usos[], int &total_usos, int cs);
bool eh_registrador(const char* token);
int obter_linha_erro(ifstream &arquivo);


// Protótipos das funções principais do montador
bool limpar_arquivo(const char *arq_entrada, const char *arq_saida);
bool primeira_passagem (const char *arq_limpo, regra_instrucao dicionario[], simbolo tabela_simbolos[], int &total_simbolos);
bool segunda_passagem(const char* arq_limpo, regra_instrucao dicionario[], codigo mem_codigo[], int &total_instrucoes, simbolo tabela_simbolos[], int total_simbolos,  simbolo_externo tabela_usos[], int &total_usos);
bool criar_ponto_objeto(const char *arq_saida, codigo mem_codigo[], simbolo tabela_simbolos[], simbolo_externo tabela_usos[], int total_simbolos, int total_instrucoes, int total_usos);
#endif
