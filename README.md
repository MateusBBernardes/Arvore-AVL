# Arvore-AVL
SISTEMA DE GERENCIAMENTO DE
EVENTOS CRÍTICOS
CIDADE INTELIGENTE


Implementação com Árvore AVL em Linguagem C

Relatório Técnico · Capturas de Testes






Data: 03 de maio de 2026
Mateus Bizerra Bernardes
 
1. Descrição Geral do Sistema
O Sistema de Gerenciamento de Eventos Críticos é uma aplicação de linha de comando desenvolvida em linguagem C, projetada para monitorar e gerenciar ocorrências urbanas em tempo real em uma cidade inteligente. O núcleo do sistema é implementado sobre uma Árvore AVL — estrutura de busca binária autobalanceável — que garante operações de inserção, busca e remoção em tempo O(log n), mesmo sob grande volume de dados.

O sistema monitora cinco categorias de eventos críticos:
•	Acidentes de trânsito
•	Falhas em semáforos
•	Interrupções de energia
•	Alagamentos
•	Incêndios

Cada evento é identificado por um ID único (gerado automaticamente), possui nível de severidade de 1 a 5, timestamp de registro, região da cidade e status (ATIVO). Ao ser encerrado, o evento é automaticamente removido da árvore, que é rebalanceada imediatamente — sem intervenção manual do operador.

1.1 Funcionalidades Principais
Categoria	Funcionalidade	Complexidade
Cadastro	Registrar novo evento (ATIVO)	O(log n)
Cadastro	Encerrar evento → remoção automática	O(log n)
Cadastro	Atualizar severidade de evento ativo	O(log n)
Consulta	Buscar evento por ID	O(log n)
Consulta	Listar ativos por intervalo de severidade	O(n)
Consulta	Listar ativos por região (em-ordem)	O(n)
Consulta	Listar por intervalo de ID (com poda)	O(k + log n)
Relatório	Listar todos os eventos em-ordem	O(n)
Relatório	Visualização estrutural da AVL	O(n)
Relatório	Painel de métricas da árvore	O(n)
 
2. Instruções de Compilação e Execução
2.1 Pré-requisitos
•	Compilador GCC 9.0 ou superior
•	Sistema operacional: Linux, macOS ou Windows (WSL/MinGW)
•	Utilitário make (opcional, mas recomendado)

2.2 Estrutura de Arquivos
Arquivo	Função
evento.h	Header único: structs, enums e protótipos de todas as funções
avl.c	Núcleo AVL: rotações, inserção, remoção automática, busca, atualização
consultas.c	Consultas avançadas: severidade, região, intervalo de ID
metricas.c	Cálculo de altura, contadores, fator de balanceamento médio e painel
util.c	Conversão de enums, timestamp atual, impressão formatada de eventos
menu.c	Interface textual interativa com submenus e validação de entradas
main.c	Ponto de entrada: inicializa a árvore e lança o menu principal

 
3. Relatório Técnico
3.1 Arquitetura do Sistema
O projeto adota separação de responsabilidades em módulos, com um único header (evento.h) como contrato entre todos os arquivos. Não há dependências de bibliotecas externas além da biblioteca padrão C (stdio.h, stdlib.h, string.h, time.h).

Camada	Módulo	Responsabilidade
Dados	evento.h	Structs No, ArvoreAVL, enums TipoEvento e StatusEvento
Núcleo AVL	avl.c	Rotações EE, DD, ED, DE; inserção, remoção, rebalanceamento
Consultas	consultas.c	Percursos especializados com e sem poda de galhos
Métricas	metricas.c	Cálculo recursivo de altura, FB médio, contadores
Utilitários	util.c	Conversão de enums, impressão visual, gerador de IDs
Interface	menu.c	Menu textual interativo, leitura validada de entradas
Inicialização	main.c	Criação da árvore e entrada no loop principal

3.2 Estrutura do Nó AVL
Cada nó da árvore representa um evento crítico e armazena todos os dados relevantes, além dos ponteiros estruturais e o campo de altura usado pelo algoritmo de balanceamento:
typedef struct No {
    int          id;           // Chave primária — critério de ordenação
    TipoEvento   tipo;          // enum: 5 categorias de evento
    int          severidade;   // 1 (baixa) a 5 (crítica)
    DataHora     timestamp;    // struct com dia, mês, ano, hora, min, seg
    char         regiao[64];   // Região da cidade
    StatusEvento status;       // ATIVO (único estado válido na árvore)
    int          altura;       // Usado pelo algoritmo AVL
    struct No   *esq, *dir;    // Ponteiros filhos
} No;

3.3 Mecanismo de Balanceamento
A árvore mantém a propriedade AVL — fator de balanceamento (FB) entre -1 e +1 em cada nó — através de quatro tipos de rotação, aplicadas automaticamente após qualquer inserção ou remoção:

Caso	Condição	Rotação aplicada	Custo
EE (Esq-Esq)	FB == -2 e FB(filho esq) <= 0	Simples à direita	O(1)
DD (Dir-Dir)	FB == +2 e FB(filho dir) >= 0	Simples à esquerda	O(1)
ED (Esq-Dir)	FB == -2 e FB(filho esq) > 0	Dupla: esq→dir	O(1)
DE (Dir-Esq)	FB == +2 e FB(filho dir) < 0	Dupla: dir→esq	O(1)

O contador global de rotações (arv->rotacoes) é incrementado a cada rotação simples executada, permitindo acompanhar o esforço de rebalanceamento ao longo de toda a sessão.

3.4 Remoção Automática ao Encerrar Evento
Ao encerrar um evento (status ATIVO → RESOLVIDO), a função avl_atualizar_status() dispara diretamente a remoção interna do nó. Não existe etapa manual de remoção. O fluxo completo é:
•	Usuário informa o ID do evento a encerrar
•	Sistema busca o nó em O(log n)
•	Valida que o evento existe e está ATIVO
•	Chama remover_rec() — que percorre e reequilibra a árvore subindo pela pilha de recursão
•	Decrementa total_nos e total_ativos atomicamente
•	Exibe confirmação ao usuário com indicação de rebalanceamento

3.5 Consulta por Intervalo de ID com Poda
A consulta de eventos por intervalo de ID (X a Y) tira proveito da propriedade de ordenação da BST para evitar visitar galhos que nunca conterão resultados:
•	Se n->id > id_max: galho direito ignorado completamente
•	Se n->id < id_min: galho esquerdo ignorado completamente
Isso reduz o número de nós visitados de O(n) para O(k + log n), onde k é o número de resultados retornados.

3.6 Métricas Disponíveis
Métrica	Cálculo	Complexidade
Altura total da árvore	Recursão pós-ordem — max(h_esq, h_dir) + 1	O(n)
Total de nós	Mantido em ArvoreAVL.total_nos (atualizado a cada op)	O(1)
Eventos ativos	Mantido em ArvoreAVL.total_ativos	O(1)
FB médio (valor absoluto)	Soma |FB| de todos os nós dividida pelo total	O(n)
Rotações realizadas	Acumuladas em ArvoreAVL.rotacoes desde o início	O(1)
 
4. Capturas de Testes Realizados
Todos os testes foram executados no binário compilado com GCC, flags -Wall -Wextra -pedantic -std=c99, sem nenhum warning. As capturas abaixo reproduzem a saída real do terminal.

Teste 1 — Inicialização e Menu Principal
Ao iniciar, o sistema exibe o cabeçalho e o menu principal com árvore vazia (0 eventos):
  ╔══════════════════════════════════════════════════╗
  ║   SISTEMA DE EVENTOS CRÍTICOS — CIDADE INTELIGENTE ║
  ║          Inicializando... Árvore AVL             ║
  ╚══════════════════════════════════════════════════╝

  ┌── MENU PRINCIPAL ─────────────────────────────┐
  │  1. Cadastros                                 │
  │  2. Consultas                                 │
  │  3. Relatórios                               │
  │  0. Sair                                     │
  └───────────────────────────────────────────────┘
  Eventos ativos: 0  |  Total na árvore: 0

Teste 2 — Inserção de 7 Eventos
Foram inseridos 7 eventos com tipos, severidades e regiões variadas. O ID é gerado automaticamente e incrementado a cada inserção. Abaixo, exemplo de dois registros:
  ── REGISTRAR NOVO EVENTO ──────────────────────────
  ID gerado automaticamente: 1
  Tipos disponíveis:
    0 - Acidente de Trânsito    1 - Falha em Semáforo
    2 - Interrupção de Energia  3 - Alagamento
    4 - Incêndio
  Tipo do evento [0-4]: 0
  Severidade [1-5]: 5
  Região da cidade: Centro
  ✔ Evento ID 1 registrado com sucesso!

  ID gerado automaticamente: 4
  Tipo do evento [0-4]: 3   Severidade [1-5]: 4   Região: Centro
  ✔ Evento ID 4 registrado com sucesso!

  Eventos ativos: 7  |  Total na árvore: 7

Teste 3 — Visualização Estrutural da Árvore AVL (7 nós)
Após as 7 inserções, a árvore ficou perfeitamente balanceada com altura 2 e FB = 0 em todos os nós, demonstrando a eficácia do rebalanceamento automático. A subárvore direita aparece acima na exibição rotacionada 90°:
  ── ESTRUTURA DA ÁRVORE (subárvore dir. acima) ────
  Formato: [ID | FB | Severidade | Status]

                [ID:7|FB:+0|Sv:3|ATIV]
        [ID:6|FB:+0|Sv:1|ATIV]
                [ID:5|FB:+0|Sv:5|ATIV]
  [ID:4|FB:+0|Sv:4|ATIV]              <- raiz
                [ID:3|FB:+0|Sv:2|ATIV]
        [ID:2|FB:+0|Sv:3|ATIV]
                [ID:1|FB:+0|Sv:5|ATIV]

Teste 4 — Consulta por Intervalo de Severidade (3 a 5)
A consulta retornou todos os eventos ativos com severidade entre 3 e 5, exibidos em ordem crescente de ID (percurso em-ordem). Total: 5 de 7 eventos:
  Eventos ATIVOS com severidade entre 3 e 5
  ─────────────────────────────────────────────────────
  ┌────────────────────────────────────────────────┐
  │  ID: 1     Tipo: Acidente de Trânsito         │
  │  Região: Centro                                │
  │  Data: 05/05/2026 00:40:56                    │
  │  Severidade: [█████] 5/5                      │
  │  Status: ATIVO                                 │
  └────────────────────────────────────────────────┘
  ┌────────────────────────────────────────────────┐
  │  ID: 4     Tipo: Alagamento                   │
  │  Região: Centro   Severidade: [████░] 4/5     │
  └────────────────────────────────────────────────┘
  ... (mais 3 eventos)
  Total encontrado: 5 evento(s).

Teste 5 — Encerramento de Evento e Remoção Automática
Ao encerrar o evento ID 3, o sistema o remove imediatamente da árvore e rebalanceia. Em seguida, a tentativa de encerrar o mesmo ID retorna erro, confirmando a remoção:
  ── ENCERRAR EVENTO ────────────────────────────────
  ID do evento a encerrar [1-999999]: 3
  ✔ Evento ID 3 encerrado e removido automaticamente da árvore.
  ℹ A árvore foi rebalanceada.

  (tentativa de encerrar ID 3 novamente)
  ID do evento a encerrar [1-999999]: 3
  ✘ Evento ID 3 não encontrado.
Após encerrar também o ID 5, o contador é atualizado corretamente:
  Eventos ativos: 5  |  Total na árvore: 5

Teste 6 — Estrutura da Árvore Após Remoções
Com os IDs 3 e 5 removidos e a árvore rebalanceada, a nova estrutura com 5 nós apresenta FB entre -1 e +1 em todos os nós, confirmando a propriedade AVL mantida:
  ── ESTRUTURA DA ÁRVORE (subárvore dir. acima) ────

                [ID:7|FB:+0|Sv:3|ATIV]
        [ID:6|FB:+1|Sv:1|ATIV]
  [ID:4|FB:+0|Sv:4|ATIV]              <- nova raiz
        [ID:2|FB:-1|Sv:3|ATIV]
                [ID:1|FB:+0|Sv:5|ATIV]
FB máximo = 1 em todos os nós → árvore balanceada. As 4 rotações realizadas durante toda a sessão foram registradas pelo contador global.

Teste 7 — Tentativa de Atualizar Evento Já Removido
O sistema bloqueia corretamente qualquer operação sobre um ID que não existe mais na árvore:
  ── ATUALIZAR SEVERIDADE ───────────────────────────
  ID do evento [1-999999]: 3
  Nova severidade [1-5]: 5
  ✘ Evento 3 não encontrado ou já está RESOLVIDO.

Teste 8 — Painel de Métricas Final
O painel exibe o estado completo da árvore após todas as operações da sessão:
  ┌─────────────────────────────────────────────┐
  │           MÉTRICAS DA ÁRVORE AVL            │
  ├─────────────────────────────────────────────┤
  │  Altura total da árvore   :   2             │
  │  Total de nós             :   5             │
  │  Eventos ativos           :   5             │
  │  Eventos resolvidos       :   0             │
  │  FB médio (|val|)         :  0.400          │
  │  Rotações realizadas      :   4             │
  └─────────────────────────────────────────────┘
Interpretação: com 5 nós e altura 2, a árvore mantém desempenho O(log 5) ≈ 2 comparações para qualquer busca. O FB médio de 0,4 indica balanceamento próximo do ideal (máximo teórico seria 1,0).

