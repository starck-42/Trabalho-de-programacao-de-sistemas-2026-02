#include "montador.h"

bool eh_registrador(const char* palavra)
{
    return (strcmp(palavra, "r0") == 0 || strcmp(palavra, "r1") == 0 || strcmp(palavra, "r2") == 0 || strcmp(palavra, "r3") == 0);
}

bool simbolo_existe(const char* nome, simbolo tabela_simbolos[], int total_simbolos)
{
    for (int i = 0; i < total_simbolos; i++)
    {
        if (strcmp(tabela_simbolos[i].nome , nome) == 0)
        {
            return true;
        }
    }
    return false;
} 

bool primeira_passagem (const char *arq_limpo, regra_instrucao dicionario[], simbolo tabela_simbolos[], int &total_simbolos)
{ // caça pelas variaveis e rotulos. ESQUECE INSTRUÇÕA
    ifstream arquivo(arq_limpo); // modo leitura
    if (!arquivo.is_open())
    {
        cout << "ERRO: Nao foi possivel abrir " <<arq_limpo << " para a primeira passagem." << endl;
        return false;
    }

    char palavra [30];
    char proxima_palavra[30];
    int contador_dados = 0;
    int contador_codigo = 0;
    int indice_instrucao; // indice da instrução no dicionario

    bool tem_palavra_no_buffer = false; // para fazer verificação de forma mais acertiva
    char buffer_palavra [30];

    while (tem_palavra_no_buffer || arquivo >> palavra) // enquanto tem palavras para ler no arquivo OU palavra_buffer tem palavra pra ser verificada
    {
        if (tem_palavra_no_buffer)
        {
            strcpy(palavra, buffer_palavra);
            tem_palavra_no_buffer = false;
        }

        // SEQUENCIA DA ANALISE DA PALAVRA

        if (strcmp (palavra, "EXTERN") == 0) // EXTERN identificado
        {
            arquivo >> palavra; // avança para o que deve ser o nome da varivavel
            if (eh_registrador(palavra)) // verifica se é um registrador // nao pode ser 
            {
                cout << "ERRO (linha " << obter_linha_erro(arquivo) << "): Instrucao invalida -> " << palavra << endl;
                arquivo.close();
                return false;
            }

            if (simbolo_existe(palavra, tabela_simbolos, total_simbolos)) // verifica se o simbolo ja esta na tabela
            { // se estiver avisa que é erro
                cout << "ERRO (linha " << obter_linha_erro(arquivo) << "): Simbolo redefinido -> " << palavra << endl;
                arquivo.close();
                return false;
            }

            //se tiver tudo certo

            strcpy(tabela_simbolos[total_simbolos].nome, palavra);
            tabela_simbolos[total_simbolos].endereco = -1;
            tabela_simbolos[total_simbolos].tipo = 2; // simblo estrangeiro EXTERN
            tabela_simbolos[total_simbolos].is_public = false;
            total_simbolos++;
            continue;

        }
        else
        {
            if (strcmp (palavra, "GLOBAL") == 0)
            {
                arquivo >> palavra; // avança para o que deve ser o nome da varivavel
                if (eh_registrador(palavra)) // verifica se é um registrador // nao pode ser 
                {
                    cout << "ERRO (linha " << obter_linha_erro(arquivo) << "): Instrucao invalida -> " << palavra << endl;
                    arquivo.close();
                    return false;
                }

                if (simbolo_existe(palavra, tabela_simbolos, total_simbolos)) // verifica se o simbolo ja esta na tabela
                { // se estiver avisa que é erro
                    cout << "ERRO (linha " << obter_linha_erro(arquivo) << "): Simbolo redefinido -> " << palavra << endl;
                    arquivo.close();
                    return false;
                }

                arquivo >> proxima_palavra; // avança pra ver se é variavel ou label

                if (strcmp (proxima_palavra, ".byte") == 0)
                {
                    arquivo >> proxima_palavra;
                    strcpy(tabela_simbolos[total_simbolos].nome, palavra);
                    tabela_simbolos[total_simbolos].endereco = contador_dados;
                    tabela_simbolos[total_simbolos].tipo = 0; // variavel .byte declarado neste arquivo
                    tabela_simbolos[total_simbolos].is_public = true;
                    contador_dados++;
                    total_simbolos++;                
                    continue;
                }
                else // é RÓTULO
                {
                    strcpy(tabela_simbolos[total_simbolos].nome, palavra);
                    tabela_simbolos[total_simbolos].endereco = contador_codigo;
                    tabela_simbolos[total_simbolos].tipo = 1; // rotulo declarado neste arquivo
                    tabela_simbolos[total_simbolos].is_public = true;                    
                    total_simbolos++;

                    strcpy(buffer_palavra, proxima_palavra);
                    tem_palavra_no_buffer = true;

                    continue;

                }
            }
        } // até aqui ele achou os EXTERN, e GLOBALs
        indice_instrucao = buscar_instrucao(palavra, dicionario);

        if (indice_instrucao != -1) // a palavra é uma instrução
        {        
            for (int i = 0; i < dicionario[indice_instrucao].num_operandos; i++) 
            {// pula a quantidade de palavras que esta instrução possui
                arquivo >> palavra; 
            }
            contador_codigo++;
        }
        else // se nao for nenhuma instrução
        {            
            if (eh_registrador(palavra)) // verifica se é um registrador // nao pode ser 
            {
                cout << "ERRO (linha " << obter_linha_erro(arquivo) << "): Instrucao invalida -> " << palavra << endl;
                arquivo.close();
                return false;
            }

            if (simbolo_existe(palavra, tabela_simbolos, total_simbolos)) // verifica se o simbolo ja esta na tabela
            { // se estiver avisa que é erro
                cout << "ERRO (linha " << obter_linha_erro(arquivo) << "): Simbolo redefinido -> " << palavra << endl;
                arquivo.close();
                return false;
            }

            // a partir daqui temos CERTEZA que é um simbolo LOCAL           
            
            if (!(arquivo >> proxima_palavra)) // detecta rotulo no final do arquivo
            {// Se você tentar ler a próxima palavra e FALHAR (porque o arquivo acabou)...
                strcpy(tabela_simbolos[total_simbolos].nome, palavra);
                tabela_simbolos[total_simbolos].endereco = contador_codigo;
                tabela_simbolos[total_simbolos].tipo = 1; // marca que é um rotulo
                tabela_simbolos[total_simbolos].is_public = false;
                total_simbolos++;
                break;
            }
            
            if (strcmp(proxima_palavra, ".byte") == 0) // detecta variavel .byte local
            {
                strcpy(tabela_simbolos[total_simbolos].nome, palavra);
                tabela_simbolos[total_simbolos].endereco = contador_dados;
                tabela_simbolos[total_simbolos].tipo = 0; // marca que é variavel
                tabela_simbolos[total_simbolos].is_public = false;
                total_simbolos++;

                arquivo >> palavra;
                contador_dados ++;
            }                
            else // analisar o rotulo com mais cuidado
            {
                // PROTECAO 2: Se a palavra desconhecida for seguida imediatamente por um registrador, 
                // ela é obrigatoriamente um erro de digitação de instrução (ex: mEv r1).
                // se a palavra subquequente do possivel simbolo for um reg ou o proprio rotulo -> NÃO PODE
                if (eh_registrador(proxima_palavra) || simbolo_existe(proxima_palavra, tabela_simbolos, total_simbolos))
                {
                    cout << "ERRO (linha " << obter_linha_erro(arquivo) << "): Instrucao invalida -> " << palavra << endl;
                    arquivo.close();
                    return false;
                }
                // FINALMENTE TEMOS CERTEZA QUE É UM ROTULO VALIDO local

                strcpy(tabela_simbolos[total_simbolos].nome, palavra);
                tabela_simbolos[total_simbolos].endereco = contador_codigo;
                tabela_simbolos[total_simbolos].tipo = 1; 
                tabela_simbolos[total_simbolos].is_public = false;
                total_simbolos++;

                indice_instrucao = buscar_instrucao(proxima_palavra, dicionario);
                // Essa próxima palavra que eu acabei de ler é uma instrução?
                if (indice_instrucao != -1) // é um instrução
                { 
                    int operandos = dicionario[indice_instrucao].num_operandos;
                    for (int i=0; i<operandos; i++)
                    {
                        arquivo >> palavra; // pula a qtd de palavras desta instrução
                    }
                contador_codigo++;
                }
                else // se nao for uma instrução
                {
                    strcpy (buffer_palavra, proxima_palavra);
                    tem_palavra_no_buffer = true;
                }
            }
        }    
    }
    arquivo.close();
    return true;
}
