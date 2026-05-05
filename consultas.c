#include <stdio.h>
#include <string.h>
#include "evento.h"

/* ─── Contador auxiliar para relatórios ─────────────── */
static int g_encontrados;

/* ═══════════════════════════════════════════════════════════
   1. LISTAGEM POR INTERVALO DE SEVERIDADE
═══════════════════════════════════════════════════════════ */
static void sev_rec(No *n, int sev_min, int sev_max) {
    if (!n) return;
    sev_rec(n->esq, sev_min, sev_max);
    if (n->status == ATIVO &&
        n->severidade >= sev_min &&
        n->severidade <= sev_max) {
        imprimir_evento(n);
        g_encontrados++;
    }
    sev_rec(n->dir, sev_min, sev_max);
}

void consulta_severidade_intervalo(ArvoreAVL *arv, int sev_min, int sev_max) {
    printf("\n  Eventos ATIVOS com severidade entre %d e %d\n", sev_min, sev_max);
    printf("  %s\n", "─────────────────────────────────────────────────────");
    g_encontrados = 0;
    sev_rec(arv->raiz, sev_min, sev_max);
    if (g_encontrados == 0)
        printf("  Nenhum evento encontrado.\n");
    else
        printf("\n  Total encontrado: %d evento(s).\n", g_encontrados);
}

/* ═══════════════════════════════════════════════════════════
   2. RELATÓRIO POR REGIÃO
═══════════════════════════════════════════════════════════ */
static void regiao_rec(No *n, const char *regiao) {
    if (!n) return;
    regiao_rec(n->esq, regiao);
    if (n->status == ATIVO &&
        strncmp(n->regiao, regiao, MAX_REGIAO) == 0) {
        imprimir_evento(n);
        g_encontrados++;
    }
    regiao_rec(n->dir, regiao);
}

void consulta_regiao(ArvoreAVL *arv, const char *regiao) {
    printf("\n  Eventos ATIVOS na região: \"%s\"\n", regiao);
    printf("  %s\n", "─────────────────────────────────────────────────────");
    g_encontrados = 0;
    regiao_rec(arv->raiz, regiao);
    if (g_encontrados == 0)
        printf("  Nenhum evento encontrado.\n");
    else
        printf("\n  Total encontrado: %d evento(s).\n", g_encontrados);
}

/* ═══════════════════════════════════════════════════════════
   3. BUSCA POR INTERVALO DE ID
═══════════════════════════════════════════════════════════ */
static void id_intervalo_rec(No *n, int id_min, int id_max) {
    if (!n) return;
    if (n->id > id_min)
        id_intervalo_rec(n->esq, id_min, id_max);

    if (n->id >= id_min && n->id <= id_max) {
        imprimir_evento(n);
        g_encontrados++;
    }
    if (n->id < id_max)
        id_intervalo_rec(n->dir, id_min, id_max);
}

void consulta_id_intervalo(ArvoreAVL *arv, int id_min, int id_max) {
    printf("\n  Eventos com ID entre %d e %d\n", id_min, id_max);
    printf("  %s\n", "─────────────────────────────────────────────────────");
    g_encontrados = 0;
    id_intervalo_rec(arv->raiz, id_min, id_max);
    if (g_encontrados == 0)
        printf("  Nenhum evento encontrado.\n");
    else
        printf("\n  Total encontrado: %d evento(s).\n", g_encontrados);
}
