#include <stdio.h>
#include <time.h>
#include <string.h>
#include "evento.h"

/* ─── Gerador de IDs sequenciais ──────────────────────── */
static int _proximo_id = 1;

int proximo_id(void) {
    return _proximo_id++;
}

/* ─── Strings dos enums ───────────────────────────────── */
const char *tipo_str(TipoEvento t) {
    switch (t) {
        case ACIDENTE_TRANSITO:   return "Acidente de Trânsito";
        case FALHA_SEMAFORO:      return "Falha em Semáforo";
        case INTERRUPCAO_ENERGIA: return "Interrupção de Energia";
        case ALAGAMENTO:          return "Alagamento";
        case INCENDIO:            return "Incêndio";
        default:                  return "Desconhecido";
    }
}

const char *status_str(StatusEvento s) {
    return (s == ATIVO) ? "ATIVO" : "RESOLVIDO";
}

/* ─── Timestamp atual ─────────────────────────────────── */
DataHora timestamp_agora(void) {
    time_t    agora = time(NULL);
    struct tm *t    = localtime(&agora);
    DataHora   dh;
    dh.dia     = t->tm_mday;
    dh.mes     = t->tm_mon + 1;
    dh.ano     = t->tm_year + 1900;
    dh.hora    = t->tm_hour;
    dh.minuto  = t->tm_min;
    dh.segundo = t->tm_sec;
    return dh;
}

/* ─── Barra de severidade visual ─────────────────────── */
static void barra_sev(int sev) {
    /* Ex.: sev=3 → [███░░] */
    printf("[");
    for (int i = 1; i <= 5; i++)
        printf(i <= sev ? "█" : "░");
    printf("] %d/5", sev);
}

/* ─── Impressão completa de um evento ────────────────── */
void imprimir_evento(const No *n) {
    if (!n) return;
    printf("\n  ┌────────────────────────────────────────────────┐\n");
    printf("  │  ID: %-5d   Tipo: %-28s│\n", n->id, tipo_str(n->tipo));
    printf("  │  Região: %-39s│\n", n->regiao);
    printf("  │  Data: %02d/%02d/%04d %02d:%02d:%02d                   │\n",
           n->timestamp.dia, n->timestamp.mes, n->timestamp.ano,
           n->timestamp.hora, n->timestamp.minuto, n->timestamp.segundo);
    printf("  │  Severidade: ");
    barra_sev(n->severidade);
    printf("                     │\n");
    printf("  │  Status: %-39s│\n", status_str(n->status));
    printf("  └────────────────────────────────────────────────┘\n");
}

/* ─── Visualização estrutural da árvore (rotada 90°) ─── */
void imprimir_arvore_visual(No *raiz, int nivel) {
    if (!raiz) return;

    imprimir_arvore_visual(raiz->dir, nivel + 1);

    for (int i = 0; i < nivel; i++) printf("        ");
    int f = (raiz->dir ? raiz->dir->altura : -1)
          - (raiz->esq ? raiz->esq->altura : -1);
    printf("[ID:%d|FB:%+d|Sv:%d|%s]\n",
           raiz->id, f, raiz->severidade,
           raiz->status == ATIVO ? "ATIV" : "RES ");

    imprimir_arvore_visual(raiz->esq, nivel + 1);
}
