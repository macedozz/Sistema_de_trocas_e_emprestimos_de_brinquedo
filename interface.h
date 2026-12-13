//
// Created by luismacedo on 06/12/2026.
//

#ifndef PROJETO_FINAL_LP1_INTERFACE_H
#define PROJETO_FINAL_LP1_INTERFACE_H

#include "func/dominio.h"

typedef struct EstadoInterface {
    int aba_atual;
    int indice_pai;
    int indice_segundo_pai;
    int scroll_historico;
}EstadoInterface;

void executar_interface(Sistema *s, int id_pai_logado);

void trocar_pai(Sistema *s, EstadoInterface *interface);

void desenhar_abas(Sistema *s, EstadoInterface *interface);

void matriz_disponibilidade(Sistema *s, EstadoInterface *interface);

void historico(Sistema *s, EstadoInterface *interface);

void cruzarAgendas(Sistema *s, EstadoInterface *interface);

#endif //PROJETO_FINAL_LP1_INTERFACE_H
