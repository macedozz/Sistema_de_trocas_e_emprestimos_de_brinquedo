//
// Created by luismacedo on 06/12/2026.
//

#include "acervo.h"
#include "historico.h"
#include "dominio.h"
#include "negociacao.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>



int cadastrar_pai(Sistema *s, const char *nome, const char *contato) {

    if (s == NULL || nome == NULL || contato == NULL) {
        return 0;
    }

    if (expandir_capacidade_pais(s) == 0) {
        return 0;
    }

    s->pais[s->quantidade_pais].id = s->proximo_id_pai;
    s->proximo_id_pai++;
    strcpy(s->pais[s->quantidade_pais].nome, nome);
    strcpy(s->pais[s->quantidade_pais].contato, contato);

    for (int i=0; i<7; i++) {
        for (int j=0; j<3; j++) {
            s->pais[s->quantidade_pais].disponibilidade[i][j] = 0;
        }
    }

    s->quantidade_pais++;

    return 1;
}

int buscar_Pai(Sistema *s, int id_pai) {

    if (s == NULL) {
        return -1;
    }

    for (int i=0; i<s->quantidade_pais; i++) {
        if (s->pais[i].id == id_pai) {
            return i;
        }
    }

    return -1;
}

void alterar_matriz_disponibilidade(Sistema *s, int id_pai, int dia, int turno, int disponibilidade) {

    if (s == NULL) {
        return;
    }

    if (dia < 0 || dia > 6) {
        return;
    }

    if (turno < 0 || turno > 2) {
        return;
    }

    if (disponibilidade < 0 || disponibilidade > 1) {
        return;
    }

    int index = buscar_Pai(s, id_pai);

    if (index != -1) {

        s->pais[index].disponibilidade[dia][turno] = disponibilidade;

    }

}


int cruzar_disponibilidade(Sistema *s, int id_proprieterio, int id_interessado, int matriz[7][3]) {

    if (s == NULL) {
        return 0;
    }

    int index_proprietario = buscar_Pai(s, id_proprieterio);
    int index_interessado = buscar_Pai(s, id_interessado);

    if (index_proprietario != -1 && index_interessado != -1) {
        for (int i=0; i<7; i++) {

            for (int j=0; j<3; j++) {
                matriz[i][j] = 0;

                if (s->pais[index_proprietario].disponibilidade[i][j] == 1) {

                    matriz[i][j] += 1;

                }

                if (s->pais[index_interessado].disponibilidade[i][j] == 1) {

                    matriz[i][j] += 2;

                }
            }
        }

        return 1;

    }

    return 0;
}


int cadastrar_brinquedo(Sistema *s, int id_proprietario, const char *nome, const char *link, const char *descricao, int condicao, Data data) {

    if ((s == NULL) || (nome == NULL) || (link == NULL) || (descricao == NULL)) {
        return 0;
    }

    if (condicao < 0 || condicao > 10) {
        return 0;
    }

    if (validar_data(data) == 0) {
        return 0;
    }

    if (buscar_Pai(s, id_proprietario) == -1) {
        return 0;
    }

    if (expandir_capacidade_brinquedos(s) == 0) {
        return 0;
    }

    s->brinquedos[s->quantidade_brinquedos].id = s->proximo_id_brinquedo;
    int id_novo = s->proximo_id_brinquedo;
    s->proximo_id_brinquedo++;

    s->brinquedos[s->quantidade_brinquedos].id_proprietario = id_proprietario;
    strcpy(s->brinquedos[s->quantidade_brinquedos].nome, nome);
    strcpy(s->brinquedos[s->quantidade_brinquedos].link, link);
    strcpy(s->brinquedos[s->quantidade_brinquedos].descricao, descricao);
    s->brinquedos[s->quantidade_brinquedos].condicao = condicao;
    s->brinquedos[s->quantidade_brinquedos].status = DISPONIVEL;

    s->quantidade_brinquedos++;

    registrar_evento(s, data, CADASTRO, id_proprietario, id_novo, 0, 0.0, descricao);

    return 1;
}

int buscar_brinquedo(Sistema *s, int id_brinquedo) {

    if (s == NULL) {
        return -1;
    }

    for (int i=0; i<s->quantidade_brinquedos; i++) {
        if (s->brinquedos[i].id == id_brinquedo) {
            return i;
        }
    }

    return -1;
}

int verificar_disponibilidade(Status_brinquedo status) {
    if (status == DISPONIVEL) {
        return 1;
    }

    return 0;
}

int remover_brinquedo(Sistema *s, int id_brinquedo, int id_usuario) {

    if (s == NULL) {
        return 0;
    }

    int index_brinquedo = buscar_brinquedo(s, id_brinquedo);

    if (index_brinquedo == -1) {
        printf("Erro: Brinquedo não encontrado\n");
        return 0;
    }

    if (id_usuario != s->brinquedos[index_brinquedo].id_proprietario) {
        printf("Erro: Somente o proprietario pode remover o brinquedo!\n");
        return 0;
    }

    if (verificar_disponibilidade(s->brinquedos[index_brinquedo].status) == 0) {
        return 0;
    }

    for (int i=s->quantidade_propostas-1; i>=0; i--) {
        if (s->propostas[i].IDs_proposta.id_brinquedo == id_brinquedo && s->propostas[i].status_proposta == NA_FILA) {
            remover_proposta(s, s->propostas[i].id_proposta);
        }
    }

    for (int i=index_brinquedo; i<s->quantidade_brinquedos-1; i++) {
        s->brinquedos[i] = s->brinquedos[i+1];
    }


    s->quantidade_brinquedos--;

    return 1;

}

void exibir_brinquedo(Brinquedo *brinquedo) {

    if (brinquedo == NULL) {
        return;
    }

    printf("\nID: %d\n", brinquedo->id);
    printf("ID do proprietario: %d\n", brinquedo->id_proprietario);
    printf("Nome do brinquedo: %s\n", brinquedo->nome);
    printf("Link do brinquedo: %s\n", brinquedo->link);
    printf("Descrição: %s\n", brinquedo->descricao);
    printf("Condição: %d\n", brinquedo->condicao);
    printf("Status: %s\n", texto_status_brinquedo(brinquedo->status));

}

void listar_brinquedos(Sistema *s) {

    if (s == NULL) {
        return;
    }

    for (int i=0; i<s->quantidade_brinquedos; i++) {
        exibir_brinquedo(&(s->brinquedos[i]));
    }

}

void listar_brinquedos_por_nome(Sistema *s, const char nome[]) {

    if (s == NULL || nome == NULL) {
        return;
    }

    for (int i=0; i<s->quantidade_brinquedos; i++) {

        if (strstr(s->brinquedos[i].nome, nome) != NULL) {
            exibir_brinquedo(&(s->brinquedos[i]));
        }

    }
}

void listar_brinquedos_por_status(Sistema *s, Status_brinquedo status) {

    if (s == NULL) {
        return;
    }

    for (int i=0; i<s->quantidade_brinquedos; i++) {

        if (s->brinquedos[i].status == status) {
            exibir_brinquedo(&(s->brinquedos[i]));
        }

    }
}