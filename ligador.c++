# include "ligador.h"

bool simbolo_global_existe(const char *nome, simbolo tabela_global[], int total_global)
{   // função para verificar se o simbolo global foi repetido
    for (int i = 0; i < total_global; i++ )
    {
        if (strcmp(tabela_global[i].nome, nome) == 0)
        {
            return true;
        }
    }
    
    return false;
}

bool passo_1_ligador(int total_arquivos, char *arquivos_obj[], simbolo tabela_global[], int &total_global, int base_codigo[], int base_dados[])
{
    int base_codigo_acumulado = 0;
    int base_dados_acumulado = 0;
    char nome[30];
    int endereco_relativo;
    int tipo;
    int endereco_final;

    for (int i = 0; i <total_arquivos; i++)
    {
        ifstream arq(arquivos_obj[i]);
        if (!arq.is_open())
        {
            cout << "ERRO: nao foi possivel abrir o arquivo objeto: " <<arquivos_obj[i] << endl;
            return false;
        }

        base_codigo[i] = base_codigo_acumulado;
        base_dados[i]  = base_dados_acumulado;

        int total_instrucoes, total_dados, total_globais;
        arq >> total_instrucoes >> total_dados >> total_globais; 

        for (int j = 0; j < total_globais; j++)
        {
            arq >> nome >> endereco_relativo >> tipo;

            //verifica se o simbolo foi redefinido
            if (simbolo_global_existe(nome, tabela_global, total_global))
            {
                cout << "ERRO: simbolo global redefinido -> " << nome << " no arquivo " <<arquivos_obj[i] << endl;
                arq.close();
                return false;
            }

            //calcula endereco final

            if (tipo == 0) // para variaveis locais
            {
                endereco_final = endereco_relativo + base_dados_acumulado;
            }
            else // para rotulos locais
            {
                endereco_final = endereco_relativo + base_codigo_acumulado;
            }

            strcpy(tabela_global[total_global].nome, nome);
            tabela_global[total_global].endereco = endereco_final;
            tabela_global[total_global].tipo = tipo;
            tabela_global[total_global].is_public = true;
            total_global++;
        }
        base_codigo_acumulado += total_instrucoes;
        base_dados_acumulado += total_dados;

        arq.close();        
    }
    return true;
}

int buscar_simbolo_global(const char *nome, simbolo tabela_global[], int total_global)
{
    for (int i=0; i < total_global; i++)
    {
        if (strcmp(tabela_global[i].nome, nome) == 0)
        {
            return tabela_global[i].endereco;
        }
    }
    return -1;
}

// PASSO 2: Carrega instruções, resolve símbolos externos e gera o executável
bool passo_2_ligador(int total_arquivos, char *arquivos_obj[], simbolo tabela_global[], int total_global, int base_codigo[], int base_dados[], const char * arq_executavel_final)
{
    codigo codigo_final[256];
    int total_instrucoes_final = 0;
    for (int i =0; i < total_arquivos; i++)
    {
        ifstream arq(arquivos_obj[i]);
        if (!arq.is_open())
        {
            cout << "ERRO: nao foi possivel abrir o arquivo objeto"<<arquivos_obj[i] << endl;
            return false;
        }

        int total_instrucoes, total_dados, total_globais;

        arq >> total_instrucoes >> total_dados >> total_globais;

        //pula a tabela de globais deste módulo / arquivo
        for (int j=0; j < total_globais; j++)
        {
            char lixo_nome[30];
            int lixo_end, lixo_tipo;
            arq >> lixo_nome >> lixo_end >> lixo_tipo;
        }

        //ler tabela de usos
        int total_usos;
        arq >> total_usos;
        simbolo_externo tabela_usos[30];
        for (int u=0; u < total_usos; u++)
        {
            arq >> tabela_usos[u].nome >> tabela_usos[u].endereco_de_uso;
        }

        // carrega codigo de maquina deste modulo para o vetor

        for (int c = 0; c < total_instrucoes; c++)
        {
            int pos_final = base_codigo[i] + c;
            arq >> codigo_final[pos_final].operador
                >> codigo_final[pos_final].op1
                >> codigo_final[pos_final].op2
                >> codigo_final[pos_final].op3;
        }

        //substitui os endereços provisorios
        for (int u =0; u < total_usos; u++)
        {
            int endereco_resolvido = buscar_simbolo_global(tabela_usos[u].nome, tabela_global, total_global);

            if (endereco_resolvido == -1)
            {
                cout << "ERRO: simbolo externo nao resolvido ->" << tabela_usos[u].nome << " no arquivo " << arquivos_obj[i] << endl;
                arq.close();
                return false;
            }

            int pos_instrucao = base_codigo[i] + tabela_usos[u].endereco_de_uso;
            int opcode = codigo_final[pos_instrucao].operador;

            if (opcode == 7 || opcode == 8)
            {
                codigo_final[pos_instrucao].op3 = endereco_resolvido;
            }
            else 
            {
                if (opcode == 4 || opcode == 9)
                {
                    codigo_final[pos_instrucao].op2 = endereco_resolvido;
                }
                else
                {
                    if (opcode == 5 || opcode == 6 || opcode == 10 || opcode == 11)
                    {
                        codigo_final[pos_instrucao].op1 = endereco_resolvido;
                    }
                }
            }
        }

        total_instrucoes_final +=total_instrucoes;
        arq.close();
    }

    //salva executavel

    ofstream saida (arq_executavel_final);
    if (!saida.is_open())
    {
        cout << "ERRO: nao foi possivel criar o executavel final: " << arq_executavel_final << endl;
        return false;
    }
    saida << total_instrucoes_final << "\n";

    for (int i = 0; i < total_instrucoes_final; i ++)
    {
        saida << codigo_final[i].operador << " "
              << codigo_final[i].op1 << " "
              << codigo_final[i].op2 << " "
              << codigo_final[i].op3 << "\n";
    }
    saida.close();
    return true;

}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cout << "ERRO: argumentos insuficientes" << endl;
        cout << "Comando correto: " << argv[0] << "<prog1.obj> <prog2.obj> <nome_do_executavel_de saida>" << endl;
        return 1;
    }

    int total_arquivos = argc - 2; // isso exclue o executavel
    char **arquivos_obj = &argv[1]; // apontap pro 1° objeto
    const char *arq_executavel_final = argv[argc - 1]; // pega nome do executavel

    simbolo tabela_global [128];
    int total_global = 0;

    int base_codigo[20];
    int base_dados[20];

    cout << "\nIniciando passo 1 no ligador..." << endl;

    if (!passo_1_ligador(total_arquivos, arquivos_obj, tabela_global, total_global, base_codigo, base_dados))
    {
        return 1;
    }

    cout << "\n--- TABELA GLOBAL DE SIMBOLOS  ---" << endl;
    for (int i=0; i < total_global; i++)
    {
        cout << "Nome: " << tabela_global[i].nome
             << "\t| Endereco final: " << tabela_global[i].endereco
             << "\t Tipo: " ;
             if (tabela_global[i].tipo == 0)
             {
                cout << "Variavel" << endl;
             }
             else
             {
                cout << "Rotulo" << endl;
             }
        cout << "----------------------------------" << endl;
    }

    cout << "\nIniciando passo 2 no ligador..." << endl;
    if (!passo_2_ligador(total_arquivos, arquivos_obj, tabela_global, total_global, base_codigo, base_dados, arq_executavel_final))
    {
        return 1;
    }

    cout << "\nExecutavel final gerado com sucesso em: " <<arq_executavel_final << endl;

    return 0;
}