#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "evento.h"

/* ═══════════════════════════════════════════════════════════
   AUXILIARES
═══════════════════════════════════════════════════════════ */
static int altura_no(No *n) { return n ? n->altura : -1; }
static int maximo(int a, int b) { return a > b ? a : b; }
static int fb(No *n) { return n ? altura_no(n->dir) - altura_no(n->esq) : 0; }
static void atualizar_altura(No *n) {
    if (n) n->altura = 1 + maximo(altura_no(n->esq), altura_no(n->dir));
}
static No *criar_no(No dados) {
    No *n = (No *)malloc(sizeof(No));
    if (!n) { fprintf(stderr, "Erro crítico: sem memória.\n"); exit(1); }
    *n = dados; n->altura = 0; n->esq = NULL; n->dir = NULL;
    return n;
}

/* ═══════════════════════════════════════════════════════════
   ROTAÇÕES
═══════════════════════════════════════════════════════════ */
static No *rot_direita(No *y, long *rotacoes) {
    No *x = y->esq, *B = x->dir;
    x->dir = y; y->esq = B;
    atualizar_altura(y); atualizar_altura(x);
    (*rotacoes)++; return x;
}
static No *rot_esquerda(No *x, long *rotacoes) {
    No *y = x->dir, *B = y->esq;
    y->esq = x; x->dir = B;
    atualizar_altura(x); atualizar_altura(y);
    (*rotacoes)++; return y;
}
static No *rot_esq_dir(No *z, long *rotacoes) {
    z->esq = rot_esquerda(z->esq, rotacoes);
    return rot_direita(z, rotacoes);
}
static No *rot_dir_esq(No *z, long *rotacoes) {
    z->dir = rot_direita(z->dir, rotacoes);
    return rot_esquerda(z, rotacoes);
}
static No *rebalancear(No *n, long *rotacoes) {
    atualizar_altura(n);
    int f = fb(n);
    if (f == -2) return fb(n->esq) <= 0 ? rot_direita(n, rotacoes) : rot_esq_dir(n, rotacoes);
    if (f ==  2) return fb(n->dir) >= 0 ? rot_esquerda(n, rotacoes) : rot_dir_esq(n, rotacoes);
    return n;
}

/* ═══════════════════════════════════════════════════════════
   INSERÇÃO
═══════════════════════════════════════════════════════════ */
static No *inserir_rec(No *raiz, No dados, long *rotacoes, int *inserido) {
    if (!raiz) { *inserido = 1; return criar_no(dados); }
    if      (dados.id < raiz->id) raiz->esq = inserir_rec(raiz->esq, dados, rotacoes, inserido);
    else if (dados.id > raiz->id) raiz->dir = inserir_rec(raiz->dir, dados, rotacoes, inserido);
    else { *inserido = 0; return raiz; }
    return rebalancear(raiz, rotacoes);
}
int avl_inserir(ArvoreAVL *arv, No dados) {
    int inserido = 0;
    arv->raiz = inserir_rec(arv->raiz, dados, &arv->rotacoes, &inserido);
    if (inserido) { arv->total_nos++; if (dados.status == ATIVO) arv->total_ativos++; }
    return inserido;
}

/* ═══════════════════════════════════════════════════════════
   REMOÇÃO INTERNA (incondicional — chamada só após validação)
═══════════════════════════════════════════════════════════ */
static No *minimo(No *n) { while (n->esq) n = n->esq; return n; }

static No *remover_rec(No *raiz, int id, long *rotacoes, int *removido) {
    if (!raiz) { *removido = 0; return NULL; }
    if      (id < raiz->id) raiz->esq = remover_rec(raiz->esq, id, rotacoes, removido);
    else if (id > raiz->id) raiz->dir = remover_rec(raiz->dir, id, rotacoes, removido);
    else {
        *removido = 1;
        if (!raiz->esq || !raiz->dir) {
            No *filho = raiz->esq ? raiz->esq : raiz->dir;
            free(raiz); return filho;
        }
        No *suc          = minimo(raiz->dir);
        raiz->id         = suc->id;
        raiz->tipo       = suc->tipo;
        raiz->severidade = suc->severidade;
        raiz->timestamp  = suc->timestamp;
        strncpy(raiz->regiao, suc->regiao, MAX_REGIAO - 1);
        raiz->status     = suc->status;
        raiz->dir = remover_rec(raiz->dir, suc->id, rotacoes, removido);
    }
    return rebalancear(raiz, rotacoes);
}

/* ═══════════════════════════════════════════════════════════
   BUSCA
═══════════════════════════════════════════════════════════ */
No *avl_buscar(ArvoreAVL *arv, int id) {
    No *cur = arv->raiz;
    while (cur) {
        if (id == cur->id) return cur;
        cur = (id < cur->id) ? cur->esq : cur->dir;
    }
    return NULL;
}

/* ═══════════════════════════════════════════════════════════
   ATUALIZAÇÃO DE STATUS
═══════════════════════════════════════════════════════════ */
int avl_atualizar_status(ArvoreAVL *arv, int id, StatusEvento novo) {
    No *n = avl_buscar(arv, id);
    if (!n) return 0;                        /* não encontrado */
    if (n->status == novo) return 2;         /* já está nesse status */

    if (novo == RESOLVIDO) {
        /* Remove o nó e rebalanceia a árvore */
        int removido = 0;
        arv->raiz = remover_rec(arv->raiz, id, &arv->rotacoes, &removido);
        if (removido) {
            arv->total_nos--;
            arv->total_ativos--;
        }
    } else {
        /* RESOLVIDO → ATIVO (raro, mas suportado) */
        n->status = novo;
        arv->total_ativos++;
    }
    return 1;
}

/* ═══════════════════════════════════════════════════════════
   ATUALIZAÇÃO DE SEVERIDADE
═══════════════════════════════════════════════════════════ */
int avl_atualizar_severidade(ArvoreAVL *arv, int id, int nova_sev) {
    No *n = avl_buscar(arv, id);
    if (!n || n->status == RESOLVIDO) return 0;
    if (nova_sev < 1 || nova_sev > 5)  return -1;
    n->severidade = nova_sev;
    return 1;
}

/* ═══════════════════════════════════════════════════════════
   CICLO DE VIDA DA ÁRVORE
═══════════════════════════════════════════════════════════ */
ArvoreAVL *criar_arvore(void) {
    ArvoreAVL *arv = (ArvoreAVL *)calloc(1, sizeof(ArvoreAVL));
    if (!arv) { fprintf(stderr, "Erro: sem memória para a árvore.\n"); exit(1); }
    return arv;
}
static void destruir_rec(No *raiz) {
    if (!raiz) return;
    destruir_rec(raiz->esq); destruir_rec(raiz->dir); free(raiz);
}
void destruir_arvore(ArvoreAVL *arv) { destruir_rec(arv->raiz); free(arv); }
