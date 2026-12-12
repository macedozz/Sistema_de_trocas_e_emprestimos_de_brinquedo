//
// Created by luismacedo on 06/12/2026.
//

#include <stdio.h>
#include "historico.h"

#include <string.h>


int registrar_evento(Sistema *s, Data data, Evento tipo_evento, int id_proprietario, int id_brinquedo, int id_interessado, float valor_multa, const char *descricao) {

    if (s == NULL) {
        return 0;
    }

    if (validar_data(data) == 0) {
        return 0;
    }

    if (descricao == NULL) {
        return 0;
    }

    if (expandir_capacidade_historico(s) == 0) {
        return 0;
    }

    s->historico[s->quantidade_historico].id_evento = s->proximo_id_historico;
    s->proximo_id_historico++;

    s->historico[s->quantidade_historico].data = data;

    s->historico[s->quantidade_historico].tipo_evento = tipo_evento;
    s->historico[s->quantidade_historico].IDs_historico.id_proprietario = id_proprietario;
    s->historico[s->quantidade_historico].IDs_historico.id_brinquedo = id_brinquedo;
    s->historico[s->quantidade_historico].IDs_historico.id_interessado = id_interessado;
    s->historico[s->quantidade_historico].valor = valor_multa;

    strcpy(s->historico[s->quantidade_historico].descricao, descricao);

    s->quantidade_historico++;
    return 1;
}

void listar_historico(const Sistema *s) {

    if (s == NULL) {
        return;
    }

    for (int i=0; i<s->quantidade_historico; i++) {
        printf("ID do evento: %d\n", s->historico[i].id_evento);
        printf("Tipo do evento: %s\n", texto_evento(s->historico[i].tipo_evento));
        printf("ID do proprietario: %d\n", s->historico[i].IDs_historico.id_proprietario);
        printf("ID do brinquedo: %d\n", s->historico[i].IDs_historico.id_brinquedo);
        printf("ID do interessado: %d\n", s->historico[i].IDs_historico.id_interessado);
        printf("Data: %d / %d / %d\n", s->historico[i].data.dia, s->historico[i].data.mes, s->historico[i].data.ano);
        printf("Valor da multa: R$ %.2f\n", s->historico[i].valor);
        printf("Descriçcao: %s\n", s->historico[i].descricao);
    }
}