#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "evento.h"

/* ─── Protótipos locais ──────────────────────────────── */
static void menu_cadastros(ArvoreAVL *arv);
static void menu_consultas(ArvoreAVL *arv);
static void menu_relatorios(ArvoreAVL *arv);

/* ─── Exibe todos eventos (em-ordem) ─────────────────── */
static void em_ordem_rec(No *n) {
    if (!n) return;
    em_ordem_rec(n->esq);
    imprimir_evento(n);
    em_ordem_rec(n->dir);
}

/* ═══════════════════════════════════════════════════════
   LEITURA DE ENTRADA COM VALIDAÇÃO
═══════════════════════════════════════════════════════ */

/* Lê um inteiro; repete se inválido */
static int ler_int(const char *prompt, int min, int max) {
    int  val;
    char buf[64];
    while (1) {
        printf("  %s [%d-%d]: ", prompt, min, max);
        if (!fgets(buf, sizeof(buf), stdin)) continue;
        char *end;
        val = (int)strtol(buf, &end, 10);
        if (end != buf && (*end == '\n' || *end == '\0') &&
            val >= min && val <= max)
            return val;
        printf("  ⚠  Valor inválido. Tente novamente.\n");
    }
}

/* Lê string não-vazia com tamanho máximo */
static void ler_str(const char *prompt, char *dest, int maxlen) {
    while (1) {
        printf("  %s: ", prompt);
        if (!fgets(dest, maxlen, stdin)) continue;
        int len = (int)strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') dest[len - 1] = '\0';
        if (strlen(dest) > 0) return;
        printf("  ⚠  Campo obrigatório.\n");
    }
}

/* ═══════════════════════════════════════════════════════
   CABEÇALHO
═══════════════════════════════════════════════════════ */
static void cabecalho(void) {
    printf("\n");
    printf("  ╔════════════════════════════════════════════════════╗\n");
    printf("  ║   SISTEMA DE EVENTOS CRÍTICOS — CIDADE INTELIGENTE ║\n");
    printf("  ╚════════════════════════════════════════════════════╝\n");
}

/* ═══════════════════════════════════════════════════════
   SUBMENU: CADASTROS
═══════════════════════════════════════════════════════ */

/* 1.1 — Registrar novo evento */
static void cadastrar_evento(ArvoreAVL *arv) {
    No ev;
    memset(&ev, 0, sizeof(ev));

    printf("\n  ── REGISTRAR NOVO EVENTO ──────────────────────────\n");

    ev.id = proximo_id();
    printf("  ID gerado automaticamente: %d\n", ev.id);

    /* Tipo */
    printf("\n  Tipos disponíveis:\n");
    printf("    0 - Acidente de Trânsito\n");
    printf("    1 - Falha em Semáforo\n");
    printf("    2 - Interrupção de Energia\n");
    printf("    3 - Alagamento\n");
    printf("    4 - Incêndio\n");
    ev.tipo = (TipoEvento)ler_int("Tipo do evento", 0, 4);

    /* Severidade */
    ev.severidade = ler_int("Severidade", 1, 5);

    /* Região */
    ler_str("Região da cidade", ev.regiao, MAX_REGIAO);

    /* Status inicial sempre ATIVO */
    ev.status    = ATIVO;
    ev.timestamp = timestamp_agora();

    if (avl_inserir(arv, ev)) {
        printf("\n  ✔ Evento ID %d registrado com sucesso!\n", ev.id);
    } else {
        printf("\n  ✘ Falha: ID %d já existe na árvore.\n", ev.id);
    }
}

/* 1.2 — Encerrar evento*/
static void encerrar_evento(ArvoreAVL *arv) {
    printf("\n  ── ENCERRAR EVENTO ────────────────────────────────\n");
    int id = ler_int("ID do evento a encerrar", 1, 999999);
    No *n  = avl_buscar(arv, id);

    if (!n) {
        printf("  ✘ Evento ID %d não encontrado.\n", id);
        return;
    }
    if (n->status == RESOLVIDO) {
        printf("  ⚠ Evento ID %d já está RESOLVIDO.\n", id);
        return;
    }
    avl_atualizar_status(arv, id, RESOLVIDO);
    printf("  ✔ Evento ID %d resolvido e removido automaticamente da árvore.\n", id);
    printf("  ℹ A árvore foi rebalanceada.\n");
}

/* 1.3 — Atualizar severidade */
static void atualizar_severidade(ArvoreAVL *arv) {
    printf("\n  ── ATUALIZAR SEVERIDADE ───────────────────────────\n");
    int id  = ler_int("ID do evento", 1, 999999);
    int sev = ler_int("Nova severidade", 1, 5);

    int r = avl_atualizar_severidade(arv, id, sev);
    if (r == 1)  printf("  ✔ Severidade do evento %d atualizada para %d.\n", id, sev);
    if (r == 0)  printf("  ✘ Evento %d não encontrado ou já está RESOLVIDO.\n", id);
    if (r == -1) printf("  ⚠ Severidade inválida.\n");
}

static void menu_cadastros(ArvoreAVL *arv) {
    int op;
    do {
        printf("\n  ┌── CADASTROS ──────────────────────────────────┐\n");
        printf("  │  1. Registrar novo evento                     │\n");
        printf("  │  2. Encerrar evento                           │\n");
        printf("  │  3. Atualizar severidade                      │\n");
        printf("  │  0. Voltar                                    │\n");
        printf("  └───────────────────────────────────────────────┘\n");
        op = ler_int("Opção", 0, 3);
        switch (op) {
            case 1: cadastrar_evento(arv);    break;
            case 2: encerrar_evento(arv);     break;
            case 3: atualizar_severidade(arv);break;
        }
    } while (op != 0);
}

/* ═══════════════════════════════════════════════════════
   SUBMENU: CONSULTAS
═══════════════════════════════════════════════════════ */

static void menu_consultas(ArvoreAVL *arv) {
    int op;
    do {
        printf("\n  ┌── CONSULTAS ──────────────────────────────────┐\n");
        printf("  │  1. Buscar evento por ID                      │\n");
        printf("  │  2. Listar ativos por intervalo de severidade │\n");
        printf("  │  3. Listar ativos por região                  │\n");
        printf("  │  4. Listar por intervalo de ID                │\n");
        printf("  │  0. Voltar                                    │\n");
        printf("  └───────────────────────────────────────────────┘\n");
        op = ler_int("Opção", 0, 4);

        switch (op) {
            case 1: {
                int id = ler_int("ID do evento", 1, 999999);
                No *n  = avl_buscar(arv, id);
                if (n) imprimir_evento(n);
                else   printf("  ✘ Evento ID %d não encontrado.\n", id);
                break;
            }
            case 2: {
                int smin = ler_int("Severidade mínima", 1, 5);
                int smax = ler_int("Severidade máxima", smin, 5);
                consulta_severidade_intervalo(arv, smin, smax);
                break;
            }
            case 3: {
                char reg[MAX_REGIAO];
                ler_str("Nome da região", reg, MAX_REGIAO);
                consulta_regiao(arv, reg);
                break;
            }
            case 4: {
                int imin = ler_int("ID mínimo", 1, 999999);
                int imax = ler_int("ID máximo", imin, 999999);
                consulta_id_intervalo(arv, imin, imax);
                break;
            }
        }
    } while (op != 0);
}

/* ═══════════════════════════════════════════════════════
   SUBMENU: RELATÓRIOS
═══════════════════════════════════════════════════════ */

static void menu_relatorios(ArvoreAVL *arv) {
    int op;
    do {
        printf("\n  ┌── RELATÓRIOS ─────────────────────────────────┐\n");
        printf("  │  1. Listar todos os eventos (em-ordem)        │\n");
        printf("  │  2. Visualizar estrutura da árvore            │\n");
        printf("  │  3. Painel de métricas                        │\n");
        printf("  │  0. Voltar                                    │\n");
        printf("  └───────────────────────────────────────────────┘\n");
        op = ler_int("Opção", 0, 3);

        switch (op) {
            case 1:
                printf("\n  ── TODOS OS EVENTOS (em-ordem por ID) ────────────\n");
                if (!arv->raiz) printf("  Árvore vazia.\n");
                else em_ordem_rec(arv->raiz);
                break;
            case 2:
                printf("\n  ── ESTRUTURA DA ÁRVORE (subárvore dir. acima) ────\n");
                printf("  Formato: [ID | FB | Severidade | Status]\n\n");
                if (!arv->raiz) printf("  Árvore vazia.\n");
                else imprimir_arvore_visual(arv->raiz, 0);
                break;
            case 3:
                exibir_metricas(arv);
                break;
        }
    } while (op != 0);
}

/* ═══════════════════════════════════════════════════════
   MENU PRINCIPAL
═══════════════════════════════════════════════════════ */
void menu_principal(ArvoreAVL *arv) {
    int op;
    do {
        cabecalho();
        printf("\n  ┌── MENU PRINCIPAL ─────────────────────────────┐\n");
        printf("  │  1. Cadastros                                 │\n");
        printf("  │  2. Consultas                                 │\n");
        printf("  │  3. Relatórios                                │\n");
        printf("  │  0. Sair                                      │\n");
        printf("  └───────────────────────────────────────────────┘\n");
        printf("  Eventos ativos: %d  |  Total na árvore: %d\n",
               arv->total_ativos, arv->total_nos);
        op = ler_int("Opção", 0, 3);
        switch (op) {
            case 1: menu_cadastros(arv);  break;
            case 2: menu_consultas(arv);  break;
            case 3: menu_relatorios(arv); break;
            case 0:
                printf("\n  Sistema encerrado. Até logo!\n\n");
                break;
        }
    } while (op != 0);
}
