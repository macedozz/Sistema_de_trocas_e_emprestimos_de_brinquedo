//
// Created by luismacedo on 06/12/2026.
//

#ifndef PROJETO_FINAL_LP1_NEGOCIACAO_CUH
#define PROJETO_FINAL_LP1_NEGOCIACAO_CUH

#include "dominio.h"


int buscar_proposta(Sistema *s, int id_proposta);

int verificar_disponibilidade(Status_brinquedo status);

int verificar_se_esta_na_fila(Sistema *s, int id_interessado);

int manifestacao_interesse(Sistema *s, int id_brinquedo, int id_interessado, Data data);

int escolher_proposta(Sistema *s, int id_proposta, int id_proprietario);

int enviar_proposta(Sistema *s, int id_proposta, int id_autor, Data data_retirada, Data data_devolucao, int dia_semana, int turno, const char *local, Data data_envio);

int remover_proposta(Sistema *s, int id_proposta);

void normalizar_ordem(Sistema *s, int id_brinquedo, int ordem_antiga);

int recusar_proposta(Sistema *s, int id_proposta, int id_proprietario);

int aceitar_proposta(Sistema *s, int id_proposta, int id_proprietario, Data data);

int buscar_emprestimo(Sistema *s, int id_emprestimo);

float multa(int dias);

int devolucao(Sistema *s, int id_proprietario, int id_emprestimo, Data data_devolucao_real);
#endif //PROJETO_FINAL_LP1_NEGOCIACAO_CUH
