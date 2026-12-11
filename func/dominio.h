//
// Created by luismacedo on 06/12/2026.
//

#ifndef PROJETO_FINAL_LP1_DOMINIO_H
#define PROJETO_FINAL_LP1_DOMINIO_H
#include <stdbool.h>

typedef enum {
    DISPONIVEL,
    EM_NEGOCIACAO,
    EMPRESTADO
}Status_brinquedo;

typedef enum {
    NA_FILA,
    NEGOCIACAO,
    ACEITA,
    RECUSADA
}Status_proposta;

typedef enum {
    INTERESSADO,
    PROPRIETARIO
}Funcao;

typedef enum {
    CADASTRO,
    INTERESSE,
    PROPOSTA,
    ACEITAR,
    EMPRESTIMO,
    DEVOLUCAO,
    COBRANCA
}Evento;

typedef struct Data {
    int ano;
    int dia;
    int mes;
}Data;

typedef struct Pai {
    int id;
    char nome[100];
    char contato[100];
    int disponibilidade[7][3];
}Pai;

typedef struct Brinquedo {
    int id;
    int id_proprietario;
    char nome[100];
    char link[150];
    char descricao[200];
    int condicao;
    Status_brinquedo status;
}Brinquedo;

typedef struct IDs_emprestimo {
    int id_brinquedo;
    int id_proprietario;
    int id_interessado;
    int id_proposta;
}IDs_emprestimo;

typedef struct Emprestimo {
    int id;
    IDs_emprestimo IDs_emprestimos;
    Data data_emprestimo;
    Data data_devolucao_prevista;
    Data data_real_devolucao;
    bool devolvido;
    int dias_atraso;
    float multa_atraso;

}Emprestimo;


typedef struct IDs_proposta {
    int id_brinquedo;
    int id_interessado;
}IDs_proposta;

typedef struct Proposta {
    int id_proposta;
    IDs_proposta IDs_proposta;
    int ordem_fila;
    Data data_retirada;
    Data data_devolucao;
    int dia_semana;
    int turno;
    char local_retirada[150];
    Evento evento;
    Funcao funcao;
    Status_proposta status_proposta;
}Proposta;

typedef struct IDs_historico {
    int id_brinquedo;
    int id_proprietario;
    int id_interessado;
}IDs_historico;

typedef struct Historico {
    int id_evento;
    IDs_historico IDs_historico;
    Data data;
    Evento tipo_evento;
    float valor;
    char descricao[200];
}Historico;

typedef struct Sistema {

    Pai *pais;
    int quantidade_pais;
    int size_vet_pai;
    int proximo_id_pai;

    Brinquedo *brinquedos;
    int quantidade_brinquedos;
    int size_vet_brinquedos;
    int proximo_id_brinquedo;

    Proposta *propostas;
    int quantidade_propostas;
    int size_vet_propostas;
    int proximo_id_proposta;

    Emprestimo *emprestimos;
    int quantidade_emprestimos;
    int size_vet_emprestimos;
    int proximo_id_emprestimo;

    Historico *historico;
    int quantidade_historico;
    int size_vet_historicos;
    int proximo_id_historico;

}Sistema;

int incializar_sistema(Sistema *s);
void liberar_sistema(Sistema *s);

int comparar_tamanhos(int, int);
int expandir_capacidade_pais(Sistema *s);
int expandir_capacidade_brinquedos(Sistema *s);
int expandir_capacidade_propostas(Sistema *s);
int expandir_capacidade_emprestimos(Sistema *s);
int expandir_capacidade_historico(Sistema *s);

int validar_data(Data data);
int calcular_diff_datas(Data data_prevista, Data data_real);

const char *texto_status_brinquedo(Status_brinquedo status_brinquedo);
const char *texto_status_proposta(Status_proposta status_proposta);
const char *texto_evento(Evento tipo);

#endif //PROJETO_FINAL_LP1_DOMINIO_H
