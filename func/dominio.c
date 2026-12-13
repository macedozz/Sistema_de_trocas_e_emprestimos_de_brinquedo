//
// Created by luismacedo on 06/12/2026.
//

/*Alocação das estruturas dentro da struct sistema*/

#include <stdlib.h>
#include <time.h>
#include "dominio.h"

int incializar_sistema(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    s->pais = NULL;
    s->brinquedos =NULL;
    s->emprestimos = NULL;
    s->historico = NULL;
    s->propostas = NULL;

    s->pais = malloc(4 * sizeof(Pai));

    if ( s->pais == NULL) {
        liberar_sistema(s);
        return 0;
    }

    s->brinquedos = malloc(4 * sizeof(Brinquedo));

    if (s->brinquedos == NULL) {
        liberar_sistema(s);
        return 0;
    }

    s->propostas = malloc(4 * sizeof(Proposta));

    if (s->propostas == NULL) {
        liberar_sistema(s);
        return 0;
    }

    s->emprestimos = malloc(4 * sizeof(Emprestimo));

    if (s->emprestimos == NULL) {
        liberar_sistema(s);
        return 0;
    }

    s->historico = malloc(4 * sizeof(Historico));

    if (s->historico == NULL) {
        liberar_sistema(s);
        return 0;
    }

    s->quantidade_pais = 0;
    s->size_vet_pais = 4;
    s->proximo_id_pai = 1;

    s->quantidade_brinquedos = 0;
    s->size_vet_brinquedos = 4;
    s->proximo_id_brinquedo = 1;

    s->quantidade_propostas = 0;
    s->size_vet_propostas = 4;
    s->proximo_id_proposta = 1;

    s->quantidade_emprestimos = 0;
    s->size_vet_emprestimos = 4;
    s->proximo_id_emprestimo = 1;

    s->quantidade_historico = 0;
    s->size_vet_historicos = 4;
    s->proximo_id_historico = 1;

    return 1;

}

void liberar_sistema(Sistema *s) {

    if (s == NULL) {
        return;
    }

    free(s->pais);
    free(s->brinquedos);
    free(s->propostas);
    free(s->emprestimos);
    free(s->historico);

    s->pais = NULL;
    s->brinquedos =NULL;
    s->emprestimos = NULL;
    s->historico = NULL;
    s->propostas = NULL;

    s->quantidade_pais = 0;
    s->size_vet_pais = 0;
    s->proximo_id_pai = 1;

    s->quantidade_brinquedos = 0;
    s->size_vet_brinquedos = 0;
    s->proximo_id_brinquedo = 1;

    s->quantidade_propostas = 0;
    s->size_vet_propostas = 0;
    s->proximo_id_proposta = 1;

    s->quantidade_emprestimos = 0;
    s->size_vet_emprestimos = 0;
    s->proximo_id_emprestimo = 1;

    s->quantidade_historico = 0;
    s->size_vet_historicos = 0;
    s->proximo_id_historico = 1;
}

int comparar_tamanhos(int capacidade, int quantidade) {

    if (quantidade >= capacidade) {
        return 1;
    }

    return 0;
}

int expandir_capacidade_pais(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    int flag = comparar_tamanhos(s->size_vet_pais, s->quantidade_pais);

    if (flag == 1) {
        Pai *tmp = realloc(s->pais, (s->size_vet_pais + 4) * sizeof(Pai));

        if (tmp == NULL) {
            return 0;
        }

        s->pais = tmp;
        s->size_vet_pais +=4;

        return 1;
    }

    return 1;
}

int expandir_capacidade_brinquedos(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    int flag = comparar_tamanhos(s->size_vet_brinquedos, s->quantidade_brinquedos);

    if (flag == 1) {
        Brinquedo *tmp = realloc(s->brinquedos, (s->size_vet_brinquedos + 4) * sizeof(Brinquedo));

        if (tmp == NULL) {
            return 0;
        }

        s->brinquedos = tmp;
        s->size_vet_brinquedos +=4;

        return 1;
    }

    return 1;
}

int expandir_capacidade_propostas(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    int flag = comparar_tamanhos(s->size_vet_propostas, s->quantidade_propostas);

    if (flag == 1) {
        Proposta *tmp = realloc(s->propostas, (s->size_vet_propostas + 4) * sizeof(Proposta));

        if (tmp == NULL) {
            return 0;
        }

        s->propostas = tmp;
        s->size_vet_propostas +=4;

        return 1;
    }

    return 1;
}

int expandir_capacidade_emprestimos(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    int flag = comparar_tamanhos(s->size_vet_emprestimos, s->quantidade_emprestimos);

    if (flag == 1) {
        Emprestimo *tmp = realloc(s->emprestimos, (s->size_vet_emprestimos + 4) * sizeof(Emprestimo));

        if (tmp == NULL) {
            return 0;
        }

        s->emprestimos = tmp;
        s->size_vet_emprestimos +=4;

        return 1;
    }

    return 1;
}

int expandir_capacidade_historico(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    int flag = comparar_tamanhos(s->size_vet_historicos, s->quantidade_historico);

    if (flag == 1) {
        Historico *tmp = realloc(s->historico, (s->size_vet_historicos + 4) * sizeof(Historico));

        if (tmp == NULL) {
            return 0;
        }

        s->historico = tmp;
        s->size_vet_historicos +=4;

        return 1;
    }

    return 1;
}

int validar_data(Data data) {

    if (data.ano < 2026 || data.mes < 1 || data.mes > 12) {
        return 0;
    }

    int dias_por_mes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int bissexto = (data.ano % 4 == 0 && data.ano % 100 != 0) || (data.ano % 400 == 0);
    if (bissexto) {
        dias_por_mes[1] = 29; // fevereiro
    }

    if (data.dia < 1 || data.dia > dias_por_mes[data.mes - 1]) {
        return 0;
    }

    return 1;

}

int calcular_diff_datas(Data data_prevista, Data data_real) {

    struct tm tPrev = {0};
    struct tm tReal = {0};

    tPrev.tm_year = data_prevista.ano - 1900; //conta anos a partir de 1900
    tPrev.tm_mon  = data_prevista.mes - 1;    // 0 a 11
    tPrev.tm_mday = data_prevista.dia;
    tPrev.tm_hour = 12;

    tReal.tm_year = data_real.ano - 1900;
    tReal.tm_mon  = data_real.mes - 1;
    tReal.tm_mday = data_real.dia;
    tReal.tm_hour = 12;

    time_t segPrev = mktime(&tPrev);
    time_t segReal = mktime(&tReal);

    return difftime(segReal, segPrev) / 86400.0;
}

const char *texto_status_brinquedo(Status_brinquedo status_brinquedo) {

    switch (status_brinquedo) {
        case DISPONIVEL: return "Disponivel";
        case EM_NEGOCIACAO: return "Em negociacao";
        case EMPRESTADO: return "Emprestado";
        default: return "Estado desconhecido";
    }

}

const char *texto_status_proposta(Status_proposta status_proposta) {

    switch (status_proposta) {
        case NA_FILA: return "Na fila";
        case NEGOCIACAO: return "Em negociacao";
        case ACEITA: return "Aceita";
        case RECUSADA: return "Recusada";
        default: return "Desconhecido";
    }
}

const char *texto_evento(Evento tipo) {
    switch (tipo) {
        case CADASTRO: return "Cadastro";
        case INTERESSE: return "Interesse";
        case PROPOSTA: return "Proposta";
        case ACEITAR: return "Aceito";
        case EMPRESTIMO: return "Emprestimo";
        case DEVOLUCAO: return "Devolucao";
        case COBRANCA: return "Cobranca";
        default: return "Desconhecido";
    }
}