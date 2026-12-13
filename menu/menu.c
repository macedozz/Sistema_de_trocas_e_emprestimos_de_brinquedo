//
// Created by luismacedo on 13/12/2026.
//

#include "menu.h"

#include "../func/acervo.h"
#include "../func/arquivos.h"
#include "../func/historico.h"
#include "../func/negociacao.h"

#include "../interface.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void listar_pais(Sistema s) {

    printf("\nPais:\n");
    for (int i=0; i<s.quantidade_pais; i++) {
        printf("ID: %d\n", s.pais[i].id);
        printf("Nome: %s\n", s.pais[i].nome);
        printf("Contato: %s\n", s.pais[i].contato);
        printf("\n");
    }
}

void listar_pais_nome_id(Sistema s) {

    printf("\nPais:\n");
    for (int i=0; i<s.quantidade_pais; i++) {
        printf("ID: %d\n", s.pais[i].id);
        printf("Nome: %s\n", s.pais[i].nome);
        printf("\n");
    }
}


Data ler_data() {

    Data data;

    printf("\nDia: ");
    scanf("%d", &data.dia);
    printf("Mês: ");
    scanf("%d", &data.mes);
    printf("Ano: ");
    scanf("%d", &data.ano);

    return data;
}

void exibir_proposta(Proposta p) {

    printf("\nID da proposta: %d\n", p.id_proposta);
    printf("ID do brinquedo: %d\n", p.IDs_proposta.id_brinquedo);
    printf("ID do interessado: %d\n", p.IDs_proposta.id_interessado);
    printf("Posicao na fila: %d\n", p.ordem_fila);
    printf("Data retirada: %d/%d/%d\n", p.data_retirada.dia, p.data_retirada.mes, p.data_retirada.ano);
    printf("Data devolucao: %d/%d/%d\n", p.data_devolucao.dia, p.data_devolucao.mes, p.data_devolucao.ano);
    printf("Local de retirada: %s\n", p.local_retirada);
    printf("Status: %s\n", texto_status_proposta(p.status_proposta));

}

void listar_propostas_enviadas(Sistema *s, int id_pai_logado) {

    printf("\n--- Propostas que voce enviou ---\n");
    for (int i = 0; i < s->quantidade_propostas; i++) {
        if (s->propostas[i].IDs_proposta.id_interessado == id_pai_logado) {
            exibir_proposta((s->propostas[i]));
        }
    }

}

void listar_propostas_recebidas(Sistema *s, int id_pai_logado) {
    printf("\n--- Propostas nos seus brinquedos ---\n");
    for (int i = 0; i < s->quantidade_propostas; i++) {
        int index_brinquedo = buscar_brinquedo(s, s->propostas[i].IDs_proposta.id_brinquedo);

        if (index_brinquedo != -1 && s->brinquedos[index_brinquedo].id_proprietario == id_pai_logado) {
            exibir_proposta((s->propostas[i]));
        }
    }
}

void exibir_emprestimo(Emprestimo *e) {
    printf("\nID do emprestimo: %d\n", e->id);
    printf("ID do brinquedo: %d\n", e->IDs_emprestimos.id_brinquedo);
    printf("ID do proprietario: %d\n", e->IDs_emprestimos.id_proprietario);
    printf("ID do interessado: %d\n", e->IDs_emprestimos.id_interessado);
    printf("Data inicio: %d/%d/%d\n", e->data_emprestimo.dia, e->data_emprestimo.mes, e->data_emprestimo.ano);
    printf("Devolucao prevista: %d/%d/%d\n", e->data_devolucao_prevista.dia, e->data_devolucao_prevista.mes, e->data_devolucao_prevista.ano);

    if (e->devolvido == true) {
        printf("Situacao: Devolvido em %d/%d/%d\n", e->data_real_devolucao.dia, e->data_real_devolucao.mes, e->data_real_devolucao.ano);
        printf("Dias de atraso: %d\n", e->dias_atraso);
        printf("Multa: R$ %.2f\n", e->multa_atraso);
    } else {
        printf("Situacao: Em andamento (ainda nao devolvido)\n");
    }
}

void listar_emprestimos(Sistema *s, int id_pai_logado) {
    printf("\n--- Seus Emprestimos ---\n");
    for (int i = 0; i < s->quantidade_emprestimos; i++) {
        if (s->emprestimos[i].IDs_emprestimos.id_proprietario == id_pai_logado ||
            s->emprestimos[i].IDs_emprestimos.id_interessado == id_pai_logado) {
            exibir_emprestimo(&(s->emprestimos[i]));
            }
    }
}

void executar_menu(Sistema *s){
    int opcao;
    int id_pai_logado = 0;

    if (s->quantidade_pais > 0) {
        id_pai_logado = s->pais[0].id;
    }

    do {

        printf("\n");

        int index_logado = buscar_Pai(s, id_pai_logado);

        if (index_logado != -1) {
            printf("\n--- USUARIO LOGADO: %s (ID: %d) ---\n", s->pais[index_logado].nome, s->pais[index_logado].id);
        }else {
            printf("Nenhum pai logado!\n");
        }


        printf("\n Opções:\n");
        printf("0 - Trocar de usuário.\n");
        printf("1 - Cadastrar pai.\n");
        printf("2 - Listar pais.\n");
        printf("3 - Listar brinquedos.\n");
        printf("4 - Cadastrar brinquedo.\n");
        printf("5 - Consultar brinquedo.\n");
        printf("6 - Remover brinquedo.\n");
        printf("7 - Manifestar interesse.\n");
        printf("8 - Negociações.\n");
        printf("9 - Emprestimos e Multas.\n");
        printf("10 - Consultar históricos, alterar disponibilidade e ver matchs.\n");
        printf("11 - Sair e salvar.\n");

        printf("\n");

        printf("Opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 0: {
                int novo_login;

                listar_pais_nome_id(*s);

                printf("Informe o ID: ");
                scanf("%d", &novo_login);

                int index_id_escolhido = buscar_Pai(s, novo_login);

                if (index_id_escolhido != -1) {
                    printf("Sucesso: Login alterado para %s", s->pais[index_id_escolhido].nome);
                    id_pai_logado = novo_login;
                }else {
                    printf("Erro: Pai não encontrado.\n");
                }
            }
                break;

            case 1: {
                char nome[100];
                char contato[100];

                printf("Informe o nome:\n");
                scanf(" %99[^\n]", nome);

                printf("Informe um contato:\n");
                scanf(" %99[^\n]", contato);

                int flag = cadastrar_pai(s, nome, contato);
                if (flag == 1) {
                    printf("Sucesso!\n");
                }else {
                    printf("Erro!");
                }
            }
                break;
            case 2:
                listar_pais(*s);
                break;
            case 3:
                listar_brinquedos(s);
                break;
            case 4: {
                int id_proprietario = id_pai_logado;
                char nome[100];
                char link[150];
                char descricao[200];
                int condicao;
                Data data;

                printf("Informe o nome do brinquedo:\n");
                scanf(" %99[^\n]", nome);
                printf("Informe o link:\n");
                scanf(" %149[^\n]", link);
                printf("Descrição:\n");
                scanf(" %199[^\n]", descricao);
                printf("Informe a condição ( de 0 a 10):\n");
                scanf("%d", &condicao);
                printf("Informe da data:\n");
                data = ler_data();

                int flag = cadastrar_brinquedo(s, id_proprietario, nome, link, descricao, condicao, data);

                if (flag == 1) {
                    printf("Sucesso!\n");
                }else {
                    printf("Erro!");
                }
            }
                break;
            case 5: {

                int operacao;
                printf("\nOpções:\n");
                printf("1 Listar todos.\n");
                printf("2 - Buscar por nome:\n");
                printf("3 - Buscar por status:\n");
                printf("4 - Sair.\n");

                printf("\n");

                printf("Opção: ");
                scanf("%d", &operacao);

                switch (operacao) {
                    case 1:
                        listar_brinquedos(s);
                        break;
                    case 2: {
                        char nome[100];
                        printf("\nInforme o nome do brinquedo: ");
                        scanf(" %99[^\n]", nome);
                        listar_brinquedos_por_nome(s, nome);
                    }
                        break;
                    case 3: {
                        int status;
                        printf("Informe o status (0 = Disponivel, 1=Negociando, 2=Emprestado): ");
                        scanf("%d", &status);
                        listar_brinquedos_por_status(s, status);
                    }
                        break;
                    case 4:
                        break;
                    default:
                        printf("Operação inválida\n");
                        break;
                }
            }
                break;
            case 6: {

                printf("\nLista de brinquedo:\n");
                listar_brinquedos(s);

                printf("\n");

                int id_brinquedo;

                printf("Informe o id do brinquedo:\n");
                scanf("%d", &id_brinquedo);

                int flag = remover_brinquedo(s, id_brinquedo, id_pai_logado);

                if (flag == 1) {
                    printf("Sucesso!\n");
                }else {
                    printf("Erro!");
                }

            }
            break;
            case 7: {
                int id_brinquedo;
                Data data;

                printf("\nInforme o ID do brinquedo:");
                scanf("%d", &id_brinquedo);

                data = ler_data();

                int flag = manifestacao_interesse(s, id_brinquedo, id_pai_logado, data);

                if (flag == 1) {
                    printf("Sucesso!\n");
                }else {
                    printf("Erro!");
                    printf("Possiveis erros: 1 - o brinquedo não existe, 2 - O dono do brinquedo não pode manifestar interesse.\n");
                }
            }
            break;
            case 8: {

                int operacao;
                printf("\nOpções:\n");
                printf("1 Listar propostas.\n");
                printf("2 - Escolher proposta.\n");
                printf("3 - Enviar proposta.\n");
                printf("4 - Aceitar proposta.\n");
                printf("5 - Recusar proposta.\n");
                printf("6 - Sair.\n");

                printf("\n");

                printf("Opção: ");
                scanf("%d", &operacao);

                switch (operacao) {
                    case 1: {
                        int opcao;

                        printf("\nOpções:\n");
                        printf("1 - Listar propostas enviadas.\n");
                        printf("2 - Listar propostas recebidas.\n");
                        printf("3 - sair.\n");

                        printf("\n");

                        printf("Opção: ");
                        scanf("%d", &opcao);

                        switch (opcao) {
                            case 1:
                                listar_propostas_enviadas(s, id_pai_logado);
                                break;
                            case 2:
                                listar_propostas_recebidas(s, id_pai_logado);
                                break;
                            case 3:
                                break;
                            default:
                                printf("Operação inválida!");
                                break;
                        }
                    }
                        break;
                    case 2: {

                        int id_proposta;

                        printf("Informe o id da proposta: ");
                        scanf("%d", &id_proposta);

                        int flag = escolher_proposta(s, id_proposta, id_pai_logado);

                        if (flag == 1) {
                            printf("Sucesso! Negociacao iniciada.\n");
                        } else {
                            printf("Erro ao escolher proposta!\n");
                            printf("Verifique se: a proposta existe, voce e o proprietario do brinquedo, a proposta esta na fila e o brinquedo esta disponivel.\n");
                        }
                    }
                    break;
                    case 3: {

                        int id_proposta;
                        Data data_retirada, data_devolucao, data_envio;
                        int dia_semana;
                        int turno;
                        char local[150];

                        printf("\nInforme o ID da proposta: ");
                        scanf("%d", &id_proposta);
                        printf("Informe a data de retirada:");
                        data_retirada = ler_data();
                        printf("Informe a data de devoluçao");
                        data_devolucao = ler_data();
                        printf("Informe o dia da semana (0=Seg, 1=Ter, 2=Qua, 3=Qui, 4=Sex, 5=Sab, 6=Dom): ");
                        scanf("%d", &dia_semana);
                        printf("Informe o turno (0=Manha, 1=Tarde, 2=Noite): ");
                        scanf("%d", &turno);
                        printf("Informe o local");
                        scanf(" %149[^\n]", local);
                        printf("Informe a data de hoje");
                        data_envio = ler_data();

                        int flag = enviar_proposta(s, id_proposta, id_pai_logado, data_retirada, data_devolucao, dia_semana, turno, local, data_envio);

                        if (flag == 1) {
                            printf("Sucesso! Proposta enviada.\n");
                        } else {
                            printf("Erro ao enviar proposta!\n");
                            printf("Verifique se: a proposta existe e esta em negociacao, voce participa dela, as datas sao validas (devolucao >= retirada) e dia/turno sao validos.\n");
                        }
                    }
                        break;
                    case 4: {
                        int id_proposta;
                        Data data_envio;

                        printf("\nInforme o ID da proposta: ");
                        scanf("%d", &id_proposta);
                        printf("Informe a data de hoje");
                        data_envio = ler_data();

                        int flag = aceitar_proposta(s, id_proposta, id_pai_logado, data_envio);

                        if (flag == 1) {
                            printf("Sucesso! Proposta aceita e emprestimo iniciado.\n");
                        } else {
                            printf("Erro ao aceitar proposta!\n");
                            printf("Verifique se: a proposta existe e esta em negociacao, voce e o proprietario, ja houve envio de datas/local e a data informada e valida.\n");
                        }
                    }
                        break;
                    case 5: {
                        int id_proposta;

                        printf("\nInforme o ID da proposta: ");
                        scanf("%d", &id_proposta);

                        int flag = recusar_proposta(s, id_proposta, id_pai_logado);
                        if (flag == 1) {
                            printf("Sucesso! Proposta recusada.\n");
                        } else {
                            printf("Erro ao recusar proposta!\n");
                            printf("Verifique se: a proposta existe, voce e o proprietario do brinquedo e ela ainda nao foi aceita.\n");
                        }
                    }
                        break;
                    case 6:
                        break;
                    default:
                        printf("Operação inválida!");
                        break;
                }

            }
                break;
            case 9:

                int operacao;
                printf("\nOpções:\n");
                printf("1 - Listar emprestimos.\n");
                printf("2 - Confirmar devolução.\n");
                printf("3 - Sair.\n");

                printf("Opção: ");
                scanf("%d", &operacao);

                switch (operacao) {
                    case 1:
                        listar_emprestimos(s, id_pai_logado);
                        break;
                    case 2: {

                        int id_emprestimo;
                        Data data_envio;

                        printf("\nInforme o ID do empréstimo: ");
                        scanf("%d", &id_emprestimo);
                        printf("Informe a data de hoje");
                        data_envio = ler_data();

                        int flag = devolucao(s, id_pai_logado, id_emprestimo, data_envio);

                        if (flag == 1) {
                            printf("Sucesso! Devolucao registrada.\n");
                        } else {
                            printf("Erro ao registrar devolucao!\n");
                            printf("Verifique se: o ID do emprestimo existe, ainda nao foi devolvido e a data informada e valida.\n");
                        }
                    }
                        break;
                    case 3:
                        break;
                    default:
                        printf("Operação inválida!\n");
                }
                break;
            case 10:
                int index_id_escolhido = buscar_Pai(s, id_pai_logado);
                executar_interface(s, index_id_escolhido);
                break;
            case 11:
                salvar_sistema(s);
                printf("Dados grvados com sucesso!\n");
                break;


        }

    } while (opcao != 11);
}