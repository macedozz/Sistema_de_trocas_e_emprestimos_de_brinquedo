//
// Created by luismacedo on 06/12/2026.
//

#ifndef PROJETO_FINAL_LP1_ACERVO_H
#define PROJETO_FINAL_LP1_ACERVO_H

#include "dominio.h"

int cadastrar_pai(Sistema *s, const char *nome, const char *contato);

int buscar_Pai(Sistema *s, int id_pai);

void alterar_matriz_disponibilidade(Sistema *s, int id_pai, int dia, int turno, int disponibilidade);

int cruzar_disponibilidade(Sistema *s, int id_proprieterio, int id_interessado, int matriz[][3]);

int cadastrar_brinquedo(Sistema *s, int id_proprietario, const char *nome, const char *link, const char *descricao, int condicao, Data data);

int buscar_brinquedo(Sistema *s, int id_brinquedo);

int remover_brinquedo(Sistema *s, int id_brinquedo, int id_usuario);

int verificar_disponibilidade(Status_brinquedo status);

void exibir_brinquedo(Brinquedo *brinquedo);

void listar_brinquedos(Sistema *s);

void listar_brinquedos_por_nome(Sistema *s, const char nome[]);

void listar_brinquedos_por_status(Sistema *s, Status_brinquedo status);

#endif //PROJETO_FINAL_LP1_ACERVO_H
