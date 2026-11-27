1) decodificar

# dicionario[✅]
# abrir, ler e limpar txt [✅]
    - abrir txt
    - varrer as linhas e pegar a parte pura da insutrção e cola-la na struct mem_codigo
    - depois passar as infromações da strcut mem codigo para um arquivo txt.

# 1° passagem: reconhecimento de simbolos (variaveis e labels)[✅]
- tabela send printada e informando quem e variavel e quem é rotulo

# 2° passagem: revisao das intruções e avisar erros [✅]
    
# Executra instruções [✅]

# Testar todos comandos da tabela [✅]

# entender esquema do op1: 0 , op1:1 ... [✅]

# melhorar printagem dos erros[✅]
 - detecções implementadas:
    - label repetido
    - qualquer branch pra label que nao foi definido
    - instrução incorreta seguida de registrador ou nome de variavel
    - variavel que nao foi definida

# mostrar linha do erro[✅]

# o montador gera um arquivo executavel pra rodar no simulador (usando argv[], evitar makefile) [✅]
-  exemplos: $gcc name.c++ -> xx  ... $ montador soma.txt soma ... $simulador ./soma

# usar .h pra seprar bem os arquivos (main, passagem 1, passagem 2) [✅]

# usar make file pra compildar tudo [✅]

# montador.c++ gerenciando as passagens e maquina_virtual.c++ rodando o simulador [✅]

_______________________________________________________

# Aula 4/09/2026 - OK

- strcut pra rodar as instruções - OK
- strcut de memoria para variaveis- OK
- tabela de simbolos PRINTAADA - OK

- voce precisa ter: pc, ds ,cs , r0, r1, r2 ,r3; TUDO INT - OK
- vai ter a numeração das instruções, e dos registradores, e provavlemnte das variaveis - OK
- PC para mem_codigo - OK
- DS para mem_data - OK
- as coisas funções e variaveis podem ter o nome que voces quiserem = OK
-  printar as strucs pra ter mais clareza e debugabilidade.

# Aula 11-09
o que o celso pediu até agora:

- maquina virtual e execução: **ler txt, ter uma "fonte da verdade" e executr o codigo com swith case.**

mais adiante:
- ele quer o montador usando .h

"eu to adiantado, só isso"
"dá pra melhorar fazendo um ponto .h"

# Fluxo completo

ler txt
1° passagem
2° passagem
GERAR arquivo executavel, disco rigdo
passar intruções pra cpu
execução com switch case

# Aula 18-09-2026
- deixar mv em loop, simulando um shell
- abrir outro terminal e rodar o montador, q egra o exectuvael
- mandar mv executar o exectuval
- o simulador só roda a maquina virtual , esse é o conceito

montador soma.txt -o soma
- simulador soma
- primpt do loop da mv;
- quando temina o programa o smulador continua ativo
- so o montador eu vou chamar na mão
- DÁ pra fazer o print da tabela de simbolos no codigo do montador, aí nao precisa do extern

- dá pra seprar as passagens em arquivos separados e usar com makefile pra gerar execuvatel om arquivos.c  independentes

#___________________________________________________________________________

# Aula 25-09

- ja pode fazer o ligador
- o professor recomendeou ler a seção do ligador do livro <https://drive.google.com/drive/u/0/folders/1GIJ3fqBq5EK8jUKonKPEHd0w0mEreg7X>

#___________________________________________________________________________

# Ligador Implementação

- ATUALIZAÇÃO DO MONTADOR
O montador gera um .obj com as seguintes coisas:

1 - lista das variaveis publicas e seus respectivos endereços

2 - lista de vairaiveis estrangeiras: é alista de variaveis/funões/labels que o arquivo nao encontrou em si proprio e tera que buscar em outro arquivo

3 - carrega o codigo de maquina numerico

- LIGADOR

Passo 1 (Cria a Tabela Global): Abre todos os .obj na ordem recebida. Descobre o tamanho de cada um. Soma o tamanho acumulado para descobrir onde cada arquivo começa. Pega os símbolos públicos de cada arquivo, soma com esse início acumulado, e guarda na Tabela Global.

Passo 2, monta o executavel, juntando os executaveis dos n .obj e ajustando o endereço das variaveis estrangeiras

# Cronograma

### Atualizar montador: montar arquivo objeto com as 2 listas de variaveis e o codigo de maquina

1. Atualizar passagem 1 para lidar com GLOBAL e EXTERN e prencher campo is_public e montar a tabel de simbolos✅

2. Atualizar passagem 2 para lidiar com GLOBAL e EXTERN, preencher vetor de ocorrencias de rotulos externos (nome do estrangeio e endereço onde ele é requerido), além de preencher mem_codigo lidando com; [✅].

3. Função para gerar codigo objeto, com lista de simbolos locais, simbolos .GLOBAL e o codigo de maquina; [✅].

### implementar ligador: faz a realocação de endereço dos simbolos e monte o mem_codigo final

1° tem que ajustar os endereços da instruções 
2°,  depois ocorrencias das variaveis

### Criar 4 arquivos para testar o ligador [✅]

### Configurar git, com comando .\commit [✅]

__________________________________________________________________________________________


### Regras de Escopo e Símbolos (Montador para o Ligador)

**1. Símbolos Locais / Privados (Padrão: `.byte` e `rótulos:`)**
*   **O que são:** Variáveis e rótulos normais definidos no arquivo (ex: `temp .byte 4` ou `Loop:`).
*   **Comportamento:** Pertencem apenas a este arquivo (`is_public = false`). Outros arquivos não têm acesso a eles, evitando conflitos de nomes no ligador.
*   **Na Passagem 1:** Entram na tabela de símbolos com endereço relativo local e `is_public = false`. Ocupam memória normalmente (`contador_dados++` ou `contador_codigo++`).

**2. Símbolos Globais / Exportados (`.GLOBAL`)**
*   **O que são:** Variáveis ou rótulos criados NESTE arquivo que você quer disponibilizar para OUTROS arquivos usarem.
*   **Comportamento:** O montador marca como `is_public = true` e exporta na Tabela de Definições do `.obj`.
*   **Na Passagem 1:** Registrados com seu endereço relativo local e `is_public = true`. Ocupam memória neste arquivo normalmente.

**3. Símbolos Externos / Importados (`.EXTERN`)**
*   **O que são:** Variáveis ou rótulos que foram criados em OUTRO arquivo e que este arquivo precisa usar.
*   **Comportamento:** O montador NÃO reserva memória (`endereco = -1`, `tipo = 2`). Serve para avisar o montador: "esse símbolo existe em outro lugar, não dê erro de símbolo indefinido".
*   **Na Passagem 1:** Adicionados na tabela como externos (`tipo = 2`). **NÃO incrementam** contadores de memória.
*   **Na Passagem 2:** Quando usados em instruções (ex: `mv r1 x`), o montador gera endereço `00` temporário e anota na **Tabela de Usos/Externos** do `.obj` a linha/endereço onde o ligador deverá preencher o valor real.

**4. O Ligador:**
*   **Passo 1:** Lê as tabelas de símbolos `.GLOBAL` de todos os arquivos e monta a **Tabela Global de Símbolos** com os endereços absolutos.
*   **Passo 2:** Lê as tabelas de `.EXTERN` de cada arquivo e faz a resolução (substitui os `00` temporários pelos endereços reais da Tabela Global).

### EXEMPLO DO ASSEMBLY
; No Arquivo 1 (quem cria e exporta):
GLOBAL total .byte 4       ; variável exportada
temp .byte 4               ; variável local/privada (só deste arquivo)
GLOBAL Iniciar             ; rótulo/função exportada

; No Arquivo 2 (quem importa de fora):
EXTERN total               ; avisa que "total" vem de fora (não gasta memória aqui)
EXTERN Iniciar             ; avisa que "Iniciar" vem de fora


---

# Aula 09-10-2026
- estudar carregador da esp32
- "estudar bem esse código e essa matéria pq ela trabalha muito bem os fundamentos da computação."

# 27-11-2026 (a fazer)
- revisar montador [✅]
- testar tudo [fazendo]
    - erro de registrador[✅]
    - erro de nome devariavel[✅]
    - erro de nome de instrução[✅]
    - erro de global e extern[✅]
    - testar ligação de arquivos diferentes


# COMANDOS PARA EXECUTAR O ROLÊ

### COMPILAR TUDO
make

### MONTAR .objeto
./montador programa1.txt programa1.obj

./montador 1_soma.txt soma.obj
./montador 2_sub.txt sub.obj
./montador 3_mul.txt mul.obj
./montador 4_div.txt div.obj

### LIGADOR
./ligador modulo1.obj modulo2.obj meu_executavel

./ligador soma.obj sub.obj mul.obj div.obj exec4.exe


### Rodar simulador
./simulador


### GIT
git add . && git commit -m "Atualizações no projeto" && git push
