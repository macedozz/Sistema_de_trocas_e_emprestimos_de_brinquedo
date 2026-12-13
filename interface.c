//
// Created by luismacedo on 06/12/2026.
//

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <raylib.h>

#define RAYGUI_IMPLEMENTATION
#include "raygui/raygui.h"

#include "interface.h"

#include "func/acervo.h"

void executar_interface(Sistema *s, int id_pai_logado) {

    if (s == NULL) {
        return;
    }

    if (id_pai_logado < 0 || id_pai_logado >= s->quantidade_pais) {
        id_pai_logado = 0;
    }

    EstadoInterface interface = {
        .aba_atual = 0,
        .indice_pai = id_pai_logado,
        .scroll_historico = 0
    };

    SetTraceLogLevel(LOG_NONE);
    InitWindow(1100, 720, "ToyBox");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        {
            ClearBackground(RAYWHITE);

            trocar_pai(s, &interface);

            desenhar_abas(s, &interface);

            switch (interface.aba_atual) {
                case 0:
                    matriz_disponibilidade(s, &interface);
                    break;
                case 1:
                    cruzarAgendas(s, &interface);
                    break;
                case 2:
                    historico(s, &interface);
                    break;


            }

        }EndDrawing();


    }CloseWindow();
}

void trocar_pai(Sistema *s, EstadoInterface *interface) {
    if (s->quantidade_pais > 0) {

        Rectangle regredir_pai = { 20, 15, 35, 30};
        Rectangle avancar_pai = {  220, 15, 35, 30};

        if (GuiButton(regredir_pai, "<")) {
            if (interface->indice_pai > 0) {
                interface->indice_pai--;
            }
        }

        if (GuiButton(avancar_pai, ">")) {
            if (interface->indice_pai < s->quantidade_pais - 1) {
                interface->indice_pai++;
            }
        }

        char info_pai[200];
        Pai *pai_atual = &s->pais[interface->indice_pai];
        snprintf(info_pai, sizeof(info_pai), "Pai ativo: %s (ID: %d)", pai_atual->nome, pai_atual->id);

        GuiLabel((Rectangle){ 65, 15, 340, 30 }, info_pai);


    }else {
        GuiLabel((Rectangle){ 20, 15, 350, 30 }, "Nenhum pai cadastrado ainda.");
    }
}

void desenhar_abas(Sistema *s, EstadoInterface *interface) {

    char *abas[3] = {
        "1. Minha Agenda",
        "2. Disponibilidade Cruzada",
        "3. Historicos"
    };

    for (int i=0; i<3; i++) {

        if (interface->aba_atual == i) {
            GuiSetState(STATE_FOCUSED);
        }

        Rectangle pos_aba = { 20.0f + (float)(i * 360), 60.0f, 340, 35.0f };
        if (GuiButton(pos_aba, abas[i])) {
            interface->aba_atual = i;
        }

        GuiSetState(STATE_NORMAL);
    }

    GuiGroupBox((Rectangle){ 20, 110, 1060, 565 }, abas[interface->aba_atual]);
}

void matriz_disponibilidade(Sistema *s, EstadoInterface *interface) {

    if (s->quantidade_pais == 0) {
        GuiLabel((Rectangle){50, 140, 500, 30}, "Cadrastre um Pai");
        return;
    }

    Pai *pai = &s->pais[interface->indice_pai];

    GuiLabel((Rectangle){240, 155, 500, 30}, "Manhã");
    GuiLabel((Rectangle){400, 155, 500, 30}, "Tarde");
    GuiLabel((Rectangle){580, 155, 500, 30}, "Noite");

    const char *dias[7] = {
        "1. Segunda",
        "2. Terça",
        "3. Quarta",
        "4. Quinta",
        "5. Sexta",
        "6. Sabado",
        "7. Domingo"
    };

    const char *turnos[3]={
        "Manha",
        "Tarde",
        "Noite"
    };

    for (int dia=0; dia<7; dia++) {
        int y = 195 + (dia * 55);

        GuiLabel((Rectangle){80, (float)(195 + (dia * 56)), 500, 30}, dias[dia]);
        for (int turno=0; turno<3; turno++) {
            int x = 220 + turno * 180;
            GuiLabel((Rectangle){(float)(220 + turno * 180), 150, 165, 40}, turnos[turno]);

            int atual = pai->disponibilidade[dia][turno];

            const char *estado[2] = {
                "Indisponivel",
                "Disponivel"
            };

            if (atual == 1) {
                DrawRectangle(x - 3, y - 3, 171, 48, GREEN);
            }else {
                DrawRectangle(x- 3, y -3, 171, 48, RED);
            }

            if (GuiButton((Rectangle){(float)x, (float)y, 165, 42}, estado[atual])) {
                alterar_matriz_disponibilidade(s, pai->id, dia, turno, 1 - atual);
            }
        }
    }
}

void historico(Sistema *s, EstadoInterface *interface) {

    if (s->quantidade_historico == 0) {
        GuiLabel((Rectangle){ 50, 150, 450, 30 }, "Nenhum evento registrado");
        return;
    }

    int linhas_visiveis = 10;

    Rectangle subir = {40, 140, 100, 30};
    Rectangle descer = {150, 140, 100, 30};

    if (GuiButton(subir, "^")) {
        if (interface->scroll_historico > 0) {
            interface->scroll_historico--;
        }
    }

    if (GuiButton(descer, "v")) {
        if (interface->scroll_historico + linhas_visiveis < s->quantidade_historico) {
            interface->scroll_historico++;
        }
    }

    char texto[60];
    snprintf(texto, sizeof(texto), "Quantidade de Registros: %d", s->quantidade_historico);
    GuiLabel((Rectangle){ 270, 140, 350, 30 }, texto);

    for (int linha=0; linha < linhas_visiveis; linha++) {
        int index = interface->scroll_historico + linha;

        if (index >= s->quantidade_historico) {
            break;
        }

        int y = 195 + (linha *45);

        if (linha % 2 == 0) {
            DrawRectangle(38, y, 1020, 40, Fade(LIGHTGRAY, 0.35f));
        }

        Historico *historico = &s->historico[index];

        char texto_linha[300];
        snprintf(texto_linha, sizeof(texto_linha), "ID: %d, Data: %d/%d/%d, Evento: %s, ID do proprietário: %d, ID do brinquedo: %d, ID do interessado: %d, valor da multa: %.2f, descrição: %s", historico->id_evento, historico->data.dia, historico->data.mes, historico->data.ano, texto_evento(historico->tipo_evento), historico->IDs_historico.id_proprietario, historico->IDs_historico.id_brinquedo, historico->IDs_historico.id_interessado, historico->valor, historico->descricao);

        GuiLabel((Rectangle){ 45, (float)y, 1005, 40 }, texto_linha);
    }
}

void cruzarAgendas(Sistema *s, EstadoInterface *interface) {

    if (s == NULL) {
        return;
    }

    if (s->quantidade_pais < 2) {
        GuiLabel((Rectangle){ 50, 150, 450, 30 }, "Minimo de dois pais cadastrados para fazer essa operação");
        return;
    }

    Rectangle regredir_segundo_pai = { 40, 138, 35, 30};
    Rectangle avancar_segundo_pai = {  260, 138, 35, 30};

    if (GuiButton(regredir_segundo_pai , "<")) {
        if (interface->indice_segundo_pai > 0) {
            interface->indice_segundo_pai--;
        }
    }

    if (GuiButton(avancar_segundo_pai, ">")) {
        if (interface->indice_segundo_pai < s->quantidade_pais - 1) {
            interface->indice_segundo_pai++;
        }
    }

    Pai *segundo_pai = &s->pais[interface->indice_segundo_pai];
    char info_segundo_pai[200];
    snprintf(info_segundo_pai, sizeof(info_segundo_pai), "Comparar com: %s (ID: %d)",
             segundo_pai->nome, segundo_pai->id);
    GuiLabel((Rectangle){ 85, 138, 350, 28 }, info_segundo_pai);

    GuiLabel((Rectangle){ 500, 138, 560, 28 },
        "VERDE = Em Comum | AZUL = Pai Ativo | LARANJA = 2o Pai | CINZA = Nenhum");

    int mapa[7][3];

    cruzar_disponibilidade(s, s->pais[interface->indice_pai].id, segundo_pai->id, mapa);


    const char *dias[7] = {
        "1. Segunda",
        "2. Terça",
        "3. Quarta",
        "4. Quinta",
        "5. Sexta",
        "6. Sabado",
        "7. Domingo"
    };

    const char *turnos[3]={
        "Manha",
        "Tarde",
        "Noite"
    };

    const char *estado[4] = {
        "Nenhum",
        "Só o pai 2",
        "Só o pai 1",
        "Em comum"
    };


    for (int dia=0; dia<7; dia++) {
        int y = 205 + (dia * 52);

        GuiLabel((Rectangle){80, (float)y, 500, 30}, dias[dia]);
        for (int turno=0; turno<3; turno++) {

            int x = 220 + turno * 180;

            GuiLabel((Rectangle){(float)(220 + turno * 180), 150, 165, 40}, turnos[turno]);

            switch (mapa[dia][turno]) {
                case 0:
                    DrawRectangle(x - 3, y - 3, 171, 48, GRAY);
                    DrawText(estado[0],x - 3, y - 3, 20, BLACK);
                    break;
                case 1:
                    DrawRectangle(x - 3, y - 3, 171, 48, BLUE);
                    DrawText(estado[2],x - 3, y - 3, 20, BLACK);
                    break;
                case 2:
                    DrawRectangle(x - 3, y - 3, 171, 48, ORANGE);
                    DrawText(estado[1],x - 3, y - 3, 20, BLACK);
                    break;
                case 3:
                    DrawRectangle(x - 3, y - 3, 171, 48, GREEN);
                    DrawText(estado[3],x - 3, y - 3, 20, BLACK);
                    break;
            }

        }
    }
}