#ifndef EVENTO_H
#define EVENTO_H

#include <time.h>

/* ═══════════════════════════════════════════════════════════
   SISTEMA DE GERENCIAMENTO DE EVENTOS CRÍTICOS
   Cidade Inteligente — Núcleo AVL
═══════════════════════════════════════════════════════════ */

/* ─── Limites ─────────────────────────────────────────── */
#define MAX_REGIAO   64
#define MAX_TIPO_STR 32

/* ─── Enumerações ─────────────────────────────────────── */
typedef enum {
    ACIDENTE_TRANSITO   = 0,
    FALHA_SEMAFORO      = 1,
    INTERRUPCAO_ENERGIA = 2,
    ALAGAMENTO          = 3,
    INCENDIO            = 4
} TipoEvento;

typedef enum {
    ATIVO    = 0,
    RESOLVIDO = 1
} StatusEvento;

/* ─── Data/Hora do evento ─────────────────────────────── */
typedef struct {
    int dia, mes, ano;
    int hora, minuto, segundo;
} DataHora;

/* ─── Nó da Árvore AVL ────────────────────────────────── */
typedef struct No {
    /* Dados do evento */
    int          id;
    TipoEvento   tipo;
    int          severidade;   /* 1 a 5 */
    DataHora     timestamp;
    char         regiao[MAX_REGIAO];
    StatusEvento status;

    /* Controle AVL */
    int          altura;
    struct No   *esq;
    struct No   *dir;
} No;

/* ─── Árvore AVL + métricas globais ──────────────────── */
typedef struct {
    No  *raiz;
    int  total_nos;
    int  total_ativos;
    long rotacoes;
} ArvoreAVL;

/* ─── Protótipos: avl.c ──────────────────────────────── */
ArvoreAVL *criar_arvore(void);
void        destruir_arvore(ArvoreAVL *arv);

int  avl_inserir(ArvoreAVL *arv, No dados);
int  avl_remover(ArvoreAVL *arv, int id);
No  *avl_buscar(ArvoreAVL *arv, int id);

int  avl_atualizar_status(ArvoreAVL *arv, int id, StatusEvento novo);
int  avl_atualizar_severidade(ArvoreAVL *arv, int id, int nova_sev);

/* ─── Protótipos: consultas.c ────────────────────────── */
void consulta_severidade_intervalo(ArvoreAVL *arv, int sev_min, int sev_max);
void consulta_regiao(ArvoreAVL *arv, const char *regiao);
void consulta_id_intervalo(ArvoreAVL *arv, int id_min, int id_max);

/* ─── Protótipos: metricas.c ─────────────────────────── */
int  metrica_altura(ArvoreAVL *arv);
int  metrica_total_nos(ArvoreAVL *arv);
int  metrica_total_ativos(ArvoreAVL *arv);
double metrica_fb_medio(ArvoreAVL *arv);
void exibir_metricas(ArvoreAVL *arv);

/* ─── Protótipos: util.c ─────────────────────────────── */
const char *tipo_str(TipoEvento t);
const char *status_str(StatusEvento s);
DataHora    timestamp_agora(void);
void        imprimir_evento(const No *n);
void        imprimir_arvore_visual(No *raiz, int nivel);
int         proximo_id(void);

#endif 
