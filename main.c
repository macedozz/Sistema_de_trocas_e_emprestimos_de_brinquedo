#include <stdio.h>
#include "func/dominio.h"
#include "func/historico.h"
#include "func/acervo.h"
#include "func/negociacao.h"
#include "func/arquivos.h"
#include "interface.h"
#include "menu/menu.h"

int main(void) {
    Sistema s;

    if (incializar_sistema(&s) == 0) {
        printf("Erro ao alocar memoria inicial do sistema!\n");
        return 1;
    }
    carregar_sistema(&s);
    executar_menu(&s);
    salvar_sistema(&s);
    liberar_sistema(&s);

    return 0;
}