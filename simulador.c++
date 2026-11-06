#include "simulador.h"

bool carregar_executavel(const char *arq_entrada, codigo mem_codigo[], int &total_instrucoes)
{
    ifstream entrada (arq_entrada); // abre o executavel no modo leitura
    if (!entrada.is_open())
    {
        cout <<"ERRO: Nao foi possivel abrir o executavel: "<< arq_entrada<< endl;
        return false;
    }

    if (!(entrada >> total_instrucoes)) //pega o primeiro numero do executavel
    { // se o arquivo estiver vazio, retorna false
        cout <<"ERRO: O executavel esta vazio." <<endl;
        return false;
    }
    
    for (int i = 0; i < total_instrucoes; i++)
    { // a cada >>, entrada manda um numero para mem_codigo
        entrada >> mem_codigo[i].operador
                >> mem_codigo[i].op1
                >> mem_codigo[i].op2
                >> mem_codigo[i].op3;
    }
    entrada.close();
    return true;
}

void executar_maquina(codigo mem_codigo[], int mem_data[])
{
    int pc = 0;
    int reg[4] = {0,0,0,0};
    bool executando = true;

    cout << "\n=== EXECUCAO DA MAQUINA VIRTUAL ===" <<endl;

    while(executando)
    {
        struct codigo instrucao = mem_codigo[pc];
        pc++;

        switch(instrucao.operador) // identifica a operação
        {
            case 0: //soma
            reg[instrucao.op1] = reg[instrucao.op1] + reg[instrucao.op2];
            break;

            case 1: //subtracao
            reg[instrucao.op1] = reg[instrucao.op1] - reg[instrucao.op2];
            break;

            case 2: //multiplicacao
            reg[instrucao.op1] = reg[instrucao.op1] * reg[instrucao.op2];
            break;

            case 3: // divisao
            if (reg[instrucao.op2] != 0)
            {
                reg[instrucao.op1] = reg[instrucao.op1] / reg[instrucao.op2];
            }
            else
            {
                cout << "ERRO: divisao por zero! PC: " << pc-1 << endl;
                executando = false;
            }
            break;

            case 4: // move
            reg[instrucao.op1] = mem_data[instrucao.op2];
            break;

            case 5: //store
            mem_data[instrucao.op1] = reg[instrucao.op2];
            break;

            case 6: // branch
            pc = instrucao.op1; // program counter aponta pro endereço do label
            break;

            case 7: //branch if equal
            if (reg[instrucao.op1] == reg[instrucao.op2])
            {
                pc = instrucao.op3;
            }
            break;

            case 8: //branch if greater than zero
            if (reg[instrucao.op1] > 0)
            {
                pc = instrucao.op2;
            }
            break;

            case 9: // branch if lower than zero
            if (reg[instrucao.op1] < 0)
            {
                pc = instrucao.op2;
            }
            break;

            case 10: // out
            cout <<"SAIDA: " << mem_data[instrucao.op1] << endl; //imprime o valor de uma variavel
            break;

            case 11: // in
            cout << "DIGITE UM VALOR: ";
            cin >> mem_data[instrucao.op1];
            break;

            case 12: // stp
            cout << "STOP" <<endl;
            executando = false;
            break;

            default: // trava de segurança
            cout <<"ERRO! Opcode desconhecido (" <<instrucao.operador << ")" <<pc-1<<endl;
            executando = false;
            break;

        }
    }
    cout <<"=== FIM DA EXECUCAO ===" <<endl;
}
