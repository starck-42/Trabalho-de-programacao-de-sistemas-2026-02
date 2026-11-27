#include "montador.h"

bool limpar_arquivo(const char *arq_entrada, const char *arq_saida)
{
    ifstream entrada(arq_entrada); // aponta pro txt original no modo leitura
    if (!entrada.is_open())
    {
        cout <<"ERRO: Nao foi possivel abrir o arquivo fonte do programa: "<< arq_entrada<< endl;
        return false;
    }

    ofstream saida (arq_saida); //aponta pro txt limpo no modo escrita
    if (!saida.is_open())
    {
        cout <<"ERRO: Nao foi possivel abrir o arquivo com programa limpo: "<< arq_saida<< endl;
        entrada.close();
        return false;
    }

    char buffer [128]; // variavel pra guardar as linhas
    while (entrada.getline(buffer, sizeof(buffer))) // pega as linhas do arquivo original
    {
        if (limpar_linha(buffer)) // se retornar verdadeiro
        {
            saida << buffer << "\n"; // escreve o codigo limpo no novo arquivo
        }
        else
        {
            saida << "\n"; // mantém a linha em branco para sincronia
        }
    } // faz isso até percorrer todas as linhas do arquivo bruto
    entrada.close();
    saida.close();
    return true;
}

bool limpar_linha(char *linha)
{
    char *comentario = strstr (linha, "//"); // procura por comentario pra fazer o corte na linha
    if (comentario != NULL)
    {
        *comentario = '\0'; 
    }

    for (int i = 0; linha[i] != '\0'; i++) // verifica se sobrou instrução na linha
    {
        if (linha[i] != ' ' && linha[i] != '\t' && linha[i] != '\r' && linha[i] != '\n')
        { // se tiver uma unica letra, ele entende que sobrou uma intrução ou label na linha
            return true;
        }
    }
    return false; // identifcou uma linha sem instrução
}

int obter_linha_erro(ifstream &arquivo)
{
    int pos = arquivo.tellg(); // pega posição em bytes do erro
    if (pos == -1) // erro no final do arquivo
    {
        arquivo.clear(); // limpa o ero do EOF
        arquivo.seekg(0, ios::end); // posiciona o ponteiro no fim do arquivo
        pos = arquivo.tellg(); // pega a posição do erro
    }
    
    arquivo.seekg(0, ios::beg);
    int linha = 1; // para printar o numero da linha onde ocorreu o erro
    char c;
    while (arquivo.tellg() < pos && arquivo.get(c)) // faz contagem dos \n 
    {// enquanto posição atual do arquivo for menor que pos do erro e o char estiver lendo um caracter
        if (c == '\n') linha++;
    }
    
    arquivo.clear();
    arquivo.seekg(pos, ios::beg); // posiciona cursor na posição do erro
    return linha; // retorna numero da linha onde o erro aconteceu
}

int buscar_instrucao(const char* nome, regra_instrucao dicionario[])
{
    for (int i = 0; i < 13; i++) // percorre o dicionario em busca do mnemonico
    {
        if (strcmp (nome, dicionario[i].nome) == 0)
        {
            return i; // retorna indice da intrução dentro do dicionario
        }
    }
    return -1; // AVISA que nao é instrução
}

bool criar_ponto_objeto(const char *arq_saida, codigo mem_codigo[], simbolo tabela_simbolos[], simbolo_externo tabela_usos[], int total_simbolos, int total_instrucoes, int total_usos)
{
    ofstream saida (arq_saida); // modo escrita para o .objeto
    if (!saida.is_open())
    {
        cout <<"ERRO: Nao foi possivel criar o .objeto: "<< arq_saida<< endl;
        return false;
    }

    int total_local = 0;
    for(int i=0; i < total_simbolos; i++) 
    {
        if (tabela_simbolos[i].tipo == 0) // CONTA QTD DE variaveis .byte
        {
            total_local ++;
        }
    }

    int total_globais = 0;
    for(int i=0; i < total_simbolos; i++) 
    {
        if (tabela_simbolos[i].is_public == true) // CONTA QTD DE SIMBOLOS GLOBAIS
        {
            total_globais ++;
        }
    }

    saida << total_instrucoes << " " << total_local << "\n"; // escreve o total de instruções e total de dados locais (.byte normal (NAO GLOBAL))
    saida << total_globais << "\n";
    
    // escreve no .obj TABELA DE VARIAVEIS GLOBAIS
    for (int i = 0; i<total_simbolos; i++ )
    {
        if (tabela_simbolos[i].is_public)
        {
            saida << tabela_simbolos[i].nome << " "
                  << tabela_simbolos[i].endereco << " "
                  << tabela_simbolos[i].tipo << "\n";
        }
    }

    //escreve no .obj TABELA DE VARIAVEIS EXTERNAS
    saida << total_usos << "\n";
    for (int i=0; i < total_usos; i++)
    {
        saida << tabela_usos[i].nome << " "
              << tabela_usos[i].endereco_de_uso << "\n";
    }

    //CÓDIGO DE MÁQUINA
    for (int i=0; i < total_instrucoes; i++)
    {
        saida << mem_codigo[i].operador << " " 
              << mem_codigo[i].op1 << " " 
              << mem_codigo[i].op2 << " " 
              << mem_codigo[i].op3 << "\n";
    }


    saida.close();
    return true;
}

int main(int argc, char *argv[]) // hmmm
{
    struct codigo mem_codigo[256]; // RAM para instruções
    int total_instrucoes = 0;
    
    simbolo tabela_simbolos[64]; // para simbolos do prorio arquivo. entram no .obj dele
    int total_simbolos = 0; 

    simbolo_externo tabela_usos[30]; // guarda nome e endereço de variaveis externas
    int total_usos = 0;

    struct regra_instrucao dicionario[13] = 
    {
        {"add", 0, 2}, {"sub", 1, 2}, {"mul", 2, 2}, {"div", 3, 2},
        {"mv", 4, 2}, {"st", 5, 2}, {"br", 6, 1}, {"beq", 7, 3},
        {"bgt", 8, 2}, {"blt", 9, 2}, {"out", 10, 1},{"in", 11, 1},
        {"stp", 12, 0}
    };

    if (argc != 3)
    {
        cout <<"ERRO: Argumentos invalidos!"<< endl;
        cout <<"Para usar o Montador: "<< argv[0]<< " <programa.txt> <meu_objeto>"<< endl;
        return 1;
    }

    const char *arq_bruto = argv[1]; // arquivo com assembly do programador
    const char *arq_limpo = "programa_limpo.txt"; // arquivo com o codigo sem comentarios
    const char *arq_obj = argv[2]; // arquivo do executavel

    if (limpar_arquivo (arq_bruto, arq_limpo)) // função que crie nova arquivo sem os comentarios e preservando as quebras de linhas
    {
        cout <<"Limpeza do arquivo concluida. Codigo puro salvo em: "<< arq_limpo << endl;
    }
    else
    {
        return 1;
    }

    if (primeira_passagem(arq_limpo, dicionario, tabela_simbolos, total_simbolos)) // cria a tabela de simbolos e detecta erros de sintaxe
    {                                                   // caça pelas variaveis e rotulos. ESQUECE INSTRUÇÕA
        cout << "\n TABELA DE SIMBOLOS GERADA" <<endl; 
        for (int i = 0; i < total_simbolos; i++) 
        {
            cout << "Nome:" << tabela_simbolos[i].nome
                 << "\t| Endereco: " << tabela_simbolos[i].endereco
                 << "\t| Tipo: ";
                 
            if (tabela_simbolos[i].tipo == 0) // .byte  GLOBAL/local
            {
                cout << "Variavel .byte";
            }
            else
            {
                if (tabela_simbolos[i].tipo == 1) // rótulo
                {
                    cout << "Rotulo";
                }
                else
                {                            
                    cout << "Extern";  //EXTERNS                  
                }                
            }

            cout <<"\t|is_public: ";

            if (tabela_simbolos[i].is_public == true) // é global?
            {
                cout << "sim" << endl;
            }
            else
            {
                cout << "nao" << endl;
            }
        }
        cout << "-------------------------------------" <<endl;
    }
    else
    {
        return 1;
    }

    if (segunda_passagem(arq_limpo, dicionario, mem_codigo, total_instrucoes, tabela_simbolos, total_simbolos, tabela_usos, total_usos))
    {
        cout <<"\n--- MEMORIA DE CODIGO COMPILADA ---" << endl; 
        for (int i = 0; i < total_instrucoes; i++)
        {
            cout << "CS["<< i << "]:"
                 <<"Opcode: " <<mem_codigo[i].operador
                 <<"     | Op1: " << mem_codigo[i].op1
                 <<"     | Op2: " << mem_codigo[i].op2
                 <<"     | Op3: " << mem_codigo[i].op3
                 << endl;
        }
        cout << "--------------------------------------------------------" << endl;

        cout <<"\n--- TABELA DOS SIMBOLOS EXTERN E SUAS OCORRENCIAS EM MEM_CODIGO ---" << endl; // printagem de EXTERNS usados em instruções
        for (int i = 0; i < total_usos; i++)
        {
            cout << "Nome: " << tabela_usos[i].nome
            << "\t| Endereco: " << tabela_usos[i].endereco_de_uso            
            << endl;
        }
        cout << "--------------------------------------------------------" << endl;

        if (criar_ponto_objeto(arq_obj, mem_codigo, tabela_simbolos, tabela_usos, total_simbolos, total_instrucoes, total_usos)) // vai gerar o .objeto agora
        {
            cout <<"Arquivo .objeto salvo com sucesso em: "<< arq_obj<< endl;
        }
        else
        {
            return 1;
        }
    }
    else
    {
        return 1;
    }

    return 0;
}