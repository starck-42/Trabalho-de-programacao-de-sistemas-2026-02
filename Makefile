CXX = g++ # compilador usado
CXXFLAGS = -Wall # ativa avisos de codigo

all: montador simulador ligador # é o -o do comando mais basico de complilação

montador: montador.c++ passagem1.c++ passagem2.c++ estruturas.h montador.h # pacote
	$(CXX) $(CXXFLAGS) montador.c++ passagem1.c++ passagem2.c++ -o montador 

ligador: ligador.c++ ligador.h estruturas.h
	$(CXX) $(CXXFLAGS) ligador.c++ -o ligador

simulador: maquina_virtual.c++ simulador.c++ estruturas.h simulador.h # pacote
	$(CXX) $(CXXFLAGS) maquina_virtual.c++ simulador.c++ -o simulador

clean:
	rm -f montador simulador ligador

# $(nome_da_variavel)
