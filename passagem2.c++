#include "montador.h"

int traduzir_operando (const char* token, simbolo tabela_simbolos[], int total_simbolos, simbolo_externo tabela_usos[], int &total_usos, int cs)
{
    if (strcmp(token, "r0") == 0) return 0;
    if (strcmp(token, "r1") == 0) return 1;
    if (strcmp(token, "r2") == 0) return 2;
    if (strcmp(token, "r3") == 0) return 3;

    for (int i = 0; i < total_simbolos; i++)
    {
        if (strcmp(tabela_simbolos[i].nome, token) == 0) // se a palavra/token for um simbolo
        {
            if (tabela_simbolos[i].tipo == 2) // extern
            {
                strcpy(tabela_usos[total_usos].nome, token); // coloca a palavra na tabela de usos
                tabela_usos[total_usos].endereco_de_uso = cs; // bota a posição em que a palavra é USADA NUMA INSTRUÇÃO, naõ incluiu a declaração
                total_usos++; // incrementa contador de usos / aparições dos extern
                return 0; // esse zero vai para o op que recebe aquele extern
            }
            else
            {
                return tabela_simbolos[i].endereco;
            }                        
        }
    }
    return -1;
}

bool segunda_passagem(const char* arq_limpo, regra_instrucao dicionario[], codigo mem_codigo[], int &total_instrucoes, simbolo tabela_simbolos[], int total_simbolos, simbolo_externo tabela_usos[], int &total_usos)
{
    ifstream arquivo (arq_limpo); // modo leitura
    if (!arquivo.is_open())
    {
        cout <<"ERRO: Nao foi possivel abrir " << arq_limpo << " para a passagem 2." << endl;
        return false;
    }

    char palavra[30];
    char proxima_palavra[30];
    int cs = 0; // aponta pra insturção atual
    bool tem_palavra_no_buffer = false;
    char buffer_palavra [30];

    while(tem_palavra_no_buffer || arquivo >> palavra) // conta qtd de instruções e guarda elas no mem_codigo
    {
        if (tem_palavra_no_buffer)
        {
            strcpy(palavra, buffer_palavra);
            tem_palavra_no_buffer = false;
        }

        if (strcmp(palavra, "EXTERN") == 0)
        {
            arquivo >> palavra; // Pular variavel extern
            continue;
        }
        else
        {
            if (strcmp(palavra, "GLOBAL") == 0)
            {
                arquivo >> palavra; // pula nome da variavel
                arquivo >> proxima_palavra;
                if (strcmp(proxima_palavra, ".byte") == 0)
                {
                    arquivo >> proxima_palavra; // pula .byte
                    continue;
                }
                else // é rotulo global
                {
                    strcpy(buffer_palavra, proxima_palavra);
                    tem_palavra_no_buffer = true;
                    continue;
                }
            }
        }

        int indice_instrucao = buscar_instrucao (palavra, dicionario);

        if (indice_instrucao == -1) // nao é instrução
        {             
            if (!(arquivo >> proxima_palavra)) break; // verifica se é end of file
            
            if (strcmp(proxima_palavra, ".byte") == 0) // verifica se é uma variavel
            {
                arquivo >> palavra; // pula palavra
                continue;
            }
            else
            {
                indice_instrucao = buscar_instrucao(proxima_palavra, dicionario);

                if (indice_instrucao == -1) // "pode ser 2 labels consecutivos, ou um label seguido de uma variavel"
                {
                    strcpy(buffer_palavra, proxima_palavra);
                    tem_palavra_no_buffer = true;
                    continue; 
                }
                else
                {
                    strcpy(palavra, proxima_palavra);
                }
            }
        }
        // certeza que é uma instrução

        mem_codigo[cs].operador = dicionario[indice_instrucao].opcode;
        mem_codigo[cs].op1 = 0;
        mem_codigo[cs].op2 = 0;
        mem_codigo[cs].op3 = 0;

        // PARTE QUE PREENCHE op1 op2 op3

        if (dicionario[indice_instrucao].num_operandos >= 1)
        {
            arquivo >> palavra;
            int valor = traduzir_operando(palavra, tabela_simbolos, total_simbolos, tabela_usos, total_usos, cs); 
            // função que retorna numero do reg ou endereço da variavel em mem data
            if (valor == -1)
            {
                cout <<"ERRO (linha " << obter_linha_erro(arquivo) << "): simbolo nao definido -> " << palavra << endl;
                arquivo.close();
                return false;
            }
            mem_codigo[cs].op1 = valor; // valor pode ser o numero do registrador, posição na memoria de codigo ou posição na memoria de dados
        }

        if (dicionario[indice_instrucao].num_operandos >= 2) // se a instrução tem 2 operandos
        {
            arquivo >> palavra;
            int valor = traduzir_operando(palavra, tabela_simbolos, total_simbolos, tabela_usos, total_usos, cs); 

            if (valor == -1)
            {
                cout <<"ERRO (linha " << obter_linha_erro(arquivo) << "): simbolo nao definido -> " << palavra << endl;
                arquivo.close();
                return false;
            }
            mem_codigo[cs].op2 = valor;
        }

         if (dicionario[indice_instrucao].num_operandos >= 3)
        {
            arquivo >> palavra;
            int valor = traduzir_operando(palavra, tabela_simbolos, total_simbolos, tabela_usos, total_usos, cs); 

            if (valor == -1)
            {
                cout <<"ERRO (linha " << obter_linha_erro(arquivo) << "): simbolo nao definido -> " << palavra << endl;
                arquivo.close();
                return false;
            }
            mem_codigo[cs].op3 = valor;
        }
        cs++; // cs relativo a este programa
    }
    total_instrucoes = cs;
    arquivo.close();
    return true;
}
