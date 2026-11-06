#include "simulador.h"

#define RESET   "\033[0m" // reseta pra fonte normal
#define BOLD    "\033[1m" // espessura da fonte
#define CYAN    "\033[36m" // cor da fonte

int main(int argc, char *argv[])
{
    int mem_data[64] = {0}; // memoria para dados, dram
    struct codigo mem_codigo[256]; // RAM para instruções
    int total_instrucoes = 0;
    string comando; // variavel qu vai receber nomes dos executaveis

//_______________________________________________ESTILO DO SIMULADOR_________________________________________
    cout << CYAN << BOLD << R"(
   _____ _____ __  __ _    _ _               _____   ____  _____  
  / ____|_   _|  \/  | |  | | |        /\   |  __ \ / __ \|  __ \ 
 | (___   | | | \  / | |  | | |       /  \  | |  | | |  | | |__) |
  \___ \  | | | |\/| | |  | | |      / /\ \ | |  | | |  | |  _  / 
  ____) |_| |_| |  | | |__| | |____ / ____ \| |__| | |__| | | \ \ 
 |_____/|_____|_|  |_|\____/|______/_/    \_\_____/ \____/|_|  \_\
)" << RESET << "\n" << endl;
    cout << CYAN << "==================================================================" << RESET << endl;
    cout << "  Digite o nome de um executavel ou " << BOLD << "'sair'" << RESET << endl;
    cout << CYAN << "------------------------------------------------------------------" << RESET << endl;
//_______________________________________________ESTILO DO SIMULADOR_________________________________________

    while (true)
    {
        cout << "\nmv> ";
        cin >> comando;

        if (comando == "sair")
        {
            cout << "Encerrando o simulador..." << endl;
            break;
        }

        // Zerar memória de dados para garantir estado limpo a cada nova execução
        for (int i = 0; i < 64; i++)
        {
            mem_data[i] = 0;
        }
        total_instrucoes = 0;

        if (carregar_executavel(comando.c_str(), mem_codigo, total_instrucoes)) // usei .c_str() pro programa alocar memoria de forma elastica pra nome do executavel pra nunca dar overflow
        {
            executar_maquina(mem_codigo, mem_data);
        }
    }

    return 0;
}