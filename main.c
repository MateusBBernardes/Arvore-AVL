#include <stdio.h>
#include "evento.h"

void menu_principal(ArvoreAVL *arv);

int main(void) {
    ArvoreAVL *arv = criar_arvore();

    printf("\n");
    printf("  ╔════════════════════════════════════════════════════╗\n");
    printf("  ║   SISTEMA DE EVENTOS CRÍTICOS — CIDADE INTELIGENTE ║\n");
    printf("  ║          Inicializando... Árvore AVL               ║\n");
    printf("  ╚════════════════════════════════════════════════════╝\n\n");

    menu_principal(arv);

    destruir_arvore(arv);
    return 0;
}
