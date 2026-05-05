#include <stdio.h>
#include <stdlib.h>
#include "evento.h"

/* ─── Altura total (percurso pós-ordem) ─────────────── */
static int altura_rec(No *n) {
    if (!n) return -1;
    int h_esq = altura_rec(n->esq);
    int h_dir = altura_rec(n->dir);
    return 1 + (h_esq > h_dir ? h_esq : h_dir);
}

int metrica_altura(ArvoreAVL *arv) {
    return altura_rec(arv->raiz);
}

/* ─── Total de nós ───────────────────────────────────── */
static int contar_nos(No *n) {
    if (!n) return 0;
    return 1 + contar_nos(n->esq) + contar_nos(n->dir);
}

int metrica_total_nos(ArvoreAVL *arv) {
    return contar_nos(arv->raiz);
}

/* ─── Total de ativos ────────────────────────────────── */
static int contar_ativos(No *n) {
    if (!n) return 0;
    int aqui = (n->status == ATIVO) ? 1 : 0;
    return aqui + contar_ativos(n->esq) + contar_ativos(n->dir);
}

int metrica_total_ativos(ArvoreAVL *arv) {
    return contar_ativos(arv->raiz);
}

/* ─── Fator de balanceamento médio ──────────────────── */
typedef struct { long soma; int count; } FbAcum;

static int fb_no(No *n) {
    if (!n) return 0;
    int h_dir = n->dir ? n->dir->altura : -1;
    int h_esq = n->esq ? n->esq->altura : -1;
    return h_dir - h_esq;
}

static void fb_rec(No *n, FbAcum *ac) {
    if (!n) return;
    int f = fb_no(n);
    ac->soma += (f < 0 ? -f : f);
    ac->count++;
    fb_rec(n->esq, ac);
    fb_rec(n->dir, ac);
}

double metrica_fb_medio(ArvoreAVL *arv) {
    FbAcum ac = {0, 0};
    fb_rec(arv->raiz, &ac);
    return ac.count ? (double)ac.soma / ac.count : 0.0;
}

/* ─── Exibição completa do painel de métricas ────────── */
void exibir_metricas(ArvoreAVL *arv) {
    int    h       = metrica_altura(arv);
    int    total   = metrica_total_nos(arv);
    int    ativos  = metrica_total_ativos(arv);
    double fb_med  = metrica_fb_medio(arv);

    printf("\n");
    printf("  ┌─────────────────────────────────────────────┐\n");
    printf("  │           MÉTRICAS DA ÁRVORE AVL            │\n");
    printf("  ├─────────────────────────────────────────────┤\n");
    printf("  │  Altura total da árvore   : %3d             │\n", h);
    printf("  │  Total de nós             : %3d             │\n", total);
    printf("  │  Eventos ativos           : %3d             │\n", ativos);
    printf("  │  Eventos resolvidos       : %3d             │\n", total - ativos);
    printf("  │  FB médio (|val|)         : %6.3f           │\n", fb_med);
    printf("  │  Rotações realizadas      : %3ld            │\n", arv->rotacoes);
    printf("  └─────────────────────────────────────────────┘\n");
}
