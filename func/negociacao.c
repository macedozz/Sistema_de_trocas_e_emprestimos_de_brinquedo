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

    int index_interessado = buscar_Pai(s, id_interessado);
    int index_brinquedo = buscar_brinquedo(s, id_brinquedo);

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

    if (s==NULL) {
        return 0;
    }

    int index_proposta = buscar_proposta(s,id_proposta);

    if (index_proposta == -1) {
        return 0;
    }

    if (s->propostas[index_proposta].status_proposta == ACEITA) {
        return 0;
    }

    int id_brinquedo_proposta = s->propostas[index_proposta].IDs_proposta.id_brinquedo;
    int ordem_antiga = s->propostas[index_proposta].ordem_fila;
    Status_proposta status_antigo = s->propostas[index_proposta].status_proposta;

    if (status_antigo == NEGOCIACAO) {
        int index_brinquedo = buscar_brinquedo(s, id_brinquedo_proposta);
        if (index_brinquedo != -1) {
            s->brinquedos[index_brinquedo].status = DISPONIVEL;
        }
    }
    for (int i=index_proposta; i<s->quantidade_propostas - 1; i++) {
        s->propostas[i] = s->propostas[i+1];
    }

    s->quantidade_propostas--;

    if (status_antigo == NA_FILA || status_antigo == NEGOCIACAO) {
        normalizar_ordem(s, id_brinquedo_proposta, ordem_antiga);
    }
    return 1;
}

int recusar_proposta(Sistema *s, int id_proposta, int id_proprietario) {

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

    if (s->brinquedos[index_brinquedo].id_proprietario != id_proprietario) {
        return 0;
    }

    if (s->propostas[index_proposta].status_proposta == ACEITA) {
        return 0;
    }

    return remover_proposta(s,id_proposta);
}

int buscar_emprestimo(Sistema *s, int id_emprestimo) {

    if (s == NULL) {
        return -1;
    }

    for (int i=0; i<s->quantidade_emprestimos; i++) {
        if (s->emprestimos[i].id == id_emprestimo) {
            return i;
        }
    }

    return -1;

}

int aceitar_proposta(Sistema *s, int id_proposta, int id_proprietario, Data data) {

    if (s == NULL || validar_data(data) == 0) {
        return 0;
    }

    int index_proposta = buscar_proposta(s, id_proposta);

    if (index_proposta == -1) {
        return 0;
    }

    int index_brinquedo = buscar_brinquedo(s, s->propostas[index_proposta].IDs_proposta.id_brinquedo);

    if (index_proposta == -1 || index_brinquedo == -1) {
        return 0;
    }

    if (s->brinquedos[index_brinquedo].id_proprietario == id_proprietario && s->propostas[index_proposta].status_proposta == NEGOCIACAO && validar_data(s->propostas[index_proposta].data_retirada) == 1 && validar_data(s->propostas[index_proposta].data_devolucao) == 1) {

        if (expandir_capacidade_emprestimos(s) == 0) {
            return 0;
        }

        s->emprestimos[s->quantidade_emprestimos].id = s->proximo_id_emprestimo;
        s->proximo_id_emprestimo++;

        s->emprestimos[s->quantidade_emprestimos].IDs_emprestimos.id_brinquedo = s->brinquedos[index_brinquedo].id;
        s->emprestimos[s->quantidade_emprestimos].IDs_emprestimos.id_proprietario = id_proprietario;
        s->emprestimos[s->quantidade_emprestimos].IDs_emprestimos.id_proposta = id_proposta;
        s->emprestimos[s->quantidade_emprestimos].IDs_emprestimos.id_interessado = s->propostas[index_proposta].IDs_proposta.id_interessado;

        s->emprestimos[s->quantidade_emprestimos].data_emprestimo = s->propostas[index_proposta].data_retirada;
        s->emprestimos[s->quantidade_emprestimos].data_devolucao_prevista = s->propostas[index_proposta].data_devolucao;

        s->emprestimos[s->quantidade_emprestimos].data_real_devolucao.dia = 0;
        s->emprestimos[s->quantidade_emprestimos].data_real_devolucao.mes = 0;
        s->emprestimos[s->quantidade_emprestimos].data_real_devolucao.ano = 0;

        s->emprestimos[s->quantidade_emprestimos].devolvido = false;
        s->emprestimos[s->quantidade_emprestimos].dias_atraso = 0;
        s->emprestimos[s->quantidade_emprestimos].multa_atraso = 0;

        int id_brinq = s->propostas[index_proposta].IDs_proposta.id_brinquedo;
        int id_inter = s->propostas[index_proposta].IDs_proposta.id_interessado;
        int id_prop  = s->brinquedos[index_brinquedo].id_proprietario;

        s->propostas[index_proposta].status_proposta = ACEITA;
        s->brinquedos[index_brinquedo].status = EMPRESTADO;

        for (int i = s->quantidade_propostas - 1; i >= 0; i--) {
            if (s->propostas[i].IDs_proposta.id_brinquedo == id_brinq &&
                s->propostas[i].status_proposta == NA_FILA) {
                remover_proposta(s, s->propostas[i].id_proposta);
                }
        }

        registrar_evento(s, data, ACEITAR, id_prop, id_brinq, id_inter, 0.0f, "Proposta aceita pelo proprietario");
        registrar_evento(s, data, EMPRESTIMO, id_prop, id_brinq, id_inter, 0.0f, "Emprestimo do brinquedo iniciado");

        s->quantidade_emprestimos++;

        return 1;
    }

    return 0;
}

float multa(int dias) {
    // taxa diaria de 5

    return dias * 5;
}

int devolucao(Sistema *s, int id_proprietario, int id_emprestimo, Data data_devolucao_real) {

    if (s == NULL || validar_data(data_devolucao_real) == 0) {
        return 0;
    }

    int index_emprestimo = buscar_emprestimo(s, id_emprestimo);

    if (index_emprestimo == -1) {
        return 0;
    }

    if (s->emprestimos[index_emprestimo].IDs_emprestimos.id_proprietario != id_proprietario) {
        return 0;
    }

    if (s->emprestimos[index_emprestimo].devolvido == true) {
        return 0;
    }

    int index_brinquedo = buscar_brinquedo(s, s->emprestimos[index_emprestimo].IDs_emprestimos.id_brinquedo);

    if (index_brinquedo == -1) {
        return 0;
    }

    s->brinquedos[index_brinquedo].status = DISPONIVEL;

    s->emprestimos[index_emprestimo].data_real_devolucao = data_devolucao_real;
    s->emprestimos[index_emprestimo].devolvido = true;

    int dias_atraso = calcular_diff_datas(s->emprestimos[index_emprestimo].data_devolucao_prevista, data_devolucao_real);

    if (dias_atraso <= 0) {
        s->emprestimos[index_emprestimo].dias_atraso = 0;
        s->emprestimos[index_emprestimo].multa_atraso = 0;

        registrar_evento(s, data_devolucao_real, DEVOLUCAO, s->emprestimos[index_emprestimo].IDs_emprestimos.id_proprietario, s->emprestimos[index_emprestimo].IDs_emprestimos.id_brinquedo, s->emprestimos[index_emprestimo].IDs_emprestimos.id_interessado, 0, "Brinquedo devolvido no prazo");
    }else {
        float valor_multa = multa(dias_atraso);

        s->emprestimos[index_emprestimo].dias_atraso = dias_atraso;
        s->emprestimos[index_emprestimo].multa_atraso = valor_multa;

        registrar_evento(s, data_devolucao_real, DEVOLUCAO, s->emprestimos[index_emprestimo].IDs_emprestimos.id_proprietario, s->emprestimos[index_emprestimo].IDs_emprestimos.id_brinquedo, s->emprestimos[index_emprestimo].IDs_emprestimos.id_interessado, valor_multa, "Brinquedo devolvido com atraso");
        registrar_evento(s, data_devolucao_real, COBRANCA, s->emprestimos[index_emprestimo].IDs_emprestimos.id_proprietario, s->emprestimos[index_emprestimo].IDs_emprestimos.id_brinquedo, s->emprestimos[index_emprestimo].IDs_emprestimos.id_interessado, valor_multa, "Cobranca por atraso na devolucao");

    }

    return 1;
}