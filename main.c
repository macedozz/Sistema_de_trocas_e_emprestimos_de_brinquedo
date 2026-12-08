#include <stdio.h>
#include "func/dominio.h"
#include "func/historico.h"

int main() {
    Sistema sistema;

    if (!incializar_sistema(&sistema)) {
        fprintf(stderr, "Erro ao inicializar o sistema.\n");
        return 1;
    }

    const Data datas[] = {
        {1, 12, 2026},
        {2, 12, 2026},
        {3, 12, 2026},
        {4, 12, 2026},
        {5, 12, 2026},
        {6, 12, 2026}
    };

    const Evento tipos[] = {
        CADASTRO, INTERESSE, PROPOSTA,
        ACEITAR, EMPRESTIMO, DEVOLUCAO
    };

    const char *descricoes[] = {
        "Brinquedo cadastrado",
        "Interesse registrado",
        "Proposta enviada",
        "Proposta aceita",
        "Emprestimo iniciado",
        "Brinquedo devolvido"
    };

    for (int i = 0; i < 6; i++) {
        if (!registrar_evento(
                &sistema,
                datas[i],
                tipos[i],
                10 + i,       /* ID do proprietario */
                20 + i,       /* ID do brinquedo */
                30 + i,       /* ID do interessado */
                0.0f,         /* Valor da multa */
                descricoes[i])) {
            fprintf(stderr, "Erro ao registrar o evento %d.\n", i + 1);
            liberar_sistema(&sistema);
            return 1;
                }
    }

    printf("Historico (%d eventos; capacidade: %d):\n",
           sistema.quantidade_historico,
           sistema.capacidade_historico);
    listar_historico(&sistema);

    liberar_sistema(&sistema);
    return 0;
}