//
// Created by luismacedo on 06/12/2026.
//

#include "negociacao.h"

#include <string.h>

#include "acervo.h"
#include "historico.h"

int buscar_proposta(Sistema *s, int id_proposta) {
    if (s == NULL) {
        return -1;
    }

    for (int i = 0; i < s->quantidade_propostas; i++) {
        if (s->propostas[i].id_proposta == id_proposta) {
            return i;
        }
    }

    return -1;
}

int verificar_se_esta_na_fila(Sistema *s, int id_interessado) {
    if (s == NULL) {
        return -1;
    }

    for (int i = 0; i < s->quantidade_propostas; i++) {
        if (s->propostas[i].IDs_proposta.id_interessado == id_interessado &&
            s->propostas[i].status_proposta == NA_FILA) {
            return i;
        }
    }

    return -1;
}

int manifestacao_interesse(Sistema *s, int id_brinquedo, int id_interessado, Data data) {
    if (s == NULL || validar_data(data) == 0) {
        return 0;
    }

    int index_brinquedo = buscar_brinquedo(s, id_brinquedo);
    int index_interessado = buscar_Pai(s, id_interessado);

    if (index_brinquedo == -1 || index_interessado == -1) {
        return 0;
    }

    if (s->brinquedos[index_brinquedo].status != DISPONIVEL) {
        return 0;
    }

    if (s->brinquedos[index_brinquedo].id_proprietario == id_interessado) {
        return 0;
    }

    int pessoas_na_fila = 0;

    for (int i = 0; i < s->quantidade_propostas; i++) {
        if (s->propostas[i].IDs_proposta.id_brinquedo == id_brinquedo &&
            (s->propostas[i].status_proposta == NA_FILA || s->propostas[i].status_proposta == NEGOCIACAO)) {
            if (s->propostas[i].IDs_proposta.id_interessado == id_interessado) {
                return 0;
            }
            pessoas_na_fila++;
        }
    }

    if (expandir_capacidade_propostas(s) == 0) {
        return 0;
    }

    s->propostas[s->quantidade_propostas].id_proposta = s->proximo_id_proposta;
    s->proximo_id_proposta++;

    s->propostas[s->quantidade_propostas].IDs_proposta.id_brinquedo = id_brinquedo;
    s->propostas[s->quantidade_propostas].IDs_proposta.id_interessado = id_interessado;
    s->propostas[s->quantidade_propostas].ordem_fila = pessoas_na_fila + 1;

    s->propostas[s->quantidade_propostas].data_retirada.dia = 0;
    s->propostas[s->quantidade_propostas].data_retirada.mes = 0;
    s->propostas[s->quantidade_propostas].data_retirada.ano = 0;

    s->propostas[s->quantidade_propostas].data_devolucao.dia = 0;
    s->propostas[s->quantidade_propostas].data_devolucao.mes = 0;
    s->propostas[s->quantidade_propostas].data_devolucao.ano = 0;

    s->propostas[s->quantidade_propostas].dia_semana = -1;
    s->propostas[s->quantidade_propostas].turno = -1;
    strcpy(s->propostas[s->quantidade_propostas].local_retirada, "");

    s->propostas[s->quantidade_propostas].funcao = INTERESSADO;
    s->propostas[s->quantidade_propostas].status_proposta = NA_FILA;

    s->quantidade_propostas++;

    registrar_evento(s, data, INTERESSE, s->brinquedos[index_brinquedo].id_proprietario,
                     id_brinquedo, id_interessado, 0.0f, "Interesse em alugar o brinquedo");

    return 1;
}

int escolher_proposta(Sistema *s, int id_proposta, int id_proprietario) {
    if (s == NULL) {
        return 0;
    }

    int index_proposta = buscar_proposta(s, id_proposta);
    if (index_proposta == -1) {
        return 0;
    }

    int index_brinquedo = buscar_brinquedo(s, s->propostas[index_proposta].IDs_proposta.id_brinquedo);
    if (index_brinquedo == -1) {
        return 0;
    }

    int id_proprietario_brinquedo = s->brinquedos[index_brinquedo].id_proprietario;
    Status_proposta *status_proposta = &s->propostas[index_proposta].status_proposta;
    Status_brinquedo *status_brinquedo = &s->brinquedos[index_brinquedo].status;

    if (id_proprietario_brinquedo != id_proprietario ||
        *status_proposta != NA_FILA ||
        *status_brinquedo != DISPONIVEL) {
        return 0;
    }

    *status_proposta = NEGOCIACAO;
    *status_brinquedo = EM_NEGOCIACAO;

    return 1;
}

int enviar_proposta(Sistema *s, int id_proposta, int id_autor, Data data_retirada, Data data_devolucao, int dia_semana, int turno, const char *local, Data data_envio) {
    if (s == NULL) {
        return 0;
    }

    int index_proposta = buscar_proposta(s, id_proposta);
    if (index_proposta == -1) {
        return 0;
    }

    int index_brinquedo = buscar_brinquedo(s, s->propostas[index_proposta].IDs_proposta.id_brinquedo);
    if (index_brinquedo == -1) {
        return 0;
    }

    if (s->propostas[index_proposta].status_proposta != NEGOCIACAO) {
        return 0;
    }

    if (validar_data(data_retirada) == 0 ||
        validar_data(data_devolucao) == 0 ||
        validar_data(data_envio) == 0) {
        return 0;
    }

    if (calcular_diff_datas(data_retirada, data_devolucao) < 0) {
        return 0;
    }

    if (dia_semana < 0 || dia_semana > 6) {
        return 0;
    }

    if (turno < 0 || turno > 2) {
        return 0;
    }

    if (local == NULL) {
        return 0;
    }

    if (s->brinquedos[index_brinquedo].id_proprietario == id_autor) {
         s->propostas[index_proposta].funcao = PROPRIETARIO;
    } else if (s->propostas[index_proposta].IDs_proposta.id_interessado == id_autor) {
         s->propostas[index_proposta].funcao = INTERESSADO;
    } else {
        return 0;
    }


    s->propostas[index_proposta].data_retirada.dia = data_retirada.dia;
    s->propostas[index_proposta].data_retirada.mes = data_retirada.mes;
    s->propostas[index_proposta].data_retirada.ano = data_retirada.ano;

    s->propostas[index_proposta].data_devolucao.dia = data_devolucao.dia;
    s->propostas[index_proposta].data_devolucao.mes = data_devolucao.mes;
    s->propostas[index_proposta].data_devolucao.ano = data_devolucao.ano;

    s->propostas[index_proposta].dia_semana = dia_semana;
    s->propostas[index_proposta].turno = turno;
    strcpy(s->propostas[index_proposta].local_retirada, local);

    int id_proprietario = s->brinquedos[index_brinquedo].id_proprietario;
    int id_brinquedo = s->brinquedos[index_brinquedo].id;
    int id_interessado = s->propostas[index_proposta].IDs_proposta.id_interessado;

    if (s->propostas[index_proposta].funcao == PROPRIETARIO) {
        registrar_evento(s, data_envio, PROPOSTA, id_proprietario, id_brinquedo, id_interessado, 0.0f, "Contraproposta enviada pelo proprietario");
    } else {
        registrar_evento(s, data_envio, PROPOSTA, id_proprietario, id_brinquedo, id_interessado, 0.0f, "Proposta enviada pelo interessado");
    }

    return 1;
}

void normalizar_ordem(Sistema *s, int id_brinquedo, int ordem_antiga) {

    for (int i=0; i<s->quantidade_propostas; i++) {
        if (s->propostas[i].IDs_proposta.id_brinquedo == id_brinquedo && (s->propostas[i].status_proposta == NA_FILA || s->propostas[i].status_proposta == NEGOCIACAO) && s->propostas[i].ordem_fila > ordem_antiga) {
            s->propostas[i].ordem_fila--;
        }
    }
}

int remover_proposta(Sistema *s, int id_proposta) {

    int index_proposta = buscar_proposta(s,id_proposta);

    if (index_proposta == -1) {
        return 0;
    }

    if (s->propostas[index_proposta].status_proposta == ACEITA) {
        return 0;
    }

    int id_brinquedo_proposta = s->propostas[index_proposta].IDs_proposta.id_brinquedo;
    int ordem_antiga = s->propostas[index_proposta].ordem_fila;

    for (int i=index_proposta; i<s->quantidade_propostas - 1; i++) {
        s->propostas[i] = s->propostas[i+1];
    }

    s->quantidade_propostas--;

    normalizar_ordem(s, id_brinquedo_proposta, ordem_antiga);

    return 1;
}

