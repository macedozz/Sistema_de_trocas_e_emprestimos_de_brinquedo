//
// Created by luismacedo on 06/12/2026.
//

#ifndef PROJETO_FINAL_LP1_HISTORICO_H
#define PROJETO_FINAL_LP1_HISTORICO_H
#include "dominio.h"

int registrar_evento(Sistema *s, Data data, Evento tipo_evento, int id_proprietario, int id_brinquedo, int id_interessado, float valor_multa, const char *descricao);

void listar_historico(const Sistema *s);
#endif //PROJETO_FINAL_LP1_HISTORICO_H
