#include <stdio.h>
#include "func/dominio.h"
#include "func/historico.h"
#include "func/acervo.h"
#include "func/negociacao.h"
#include "func/arquivos.h"

int main(void) {
    Sistema s;

    /* Ajuste para inicializar_sistema(&s) se ja tiver corrigido o 'i' no dominio.h */
    if (incializar_sistema(&s) == 0) {
        printf("Erro ao alocar memoria inicial do sistema!\n");
        return 1;
    }

    printf("=== 1. CADASTRO DE PAIS (TESTANDO REALLOC > 4) ===\n");
    cadastrar_pai(&s, "Maria Silva", "maria@email.com - Centro");      /* ID 1 */
    cadastrar_pai(&s, "Joao Souza", "joao@email.com - Jardim");        /* ID 2 */
    cadastrar_pai(&s, "Ana Costa", "ana@email.com - Bela Vista");      /* ID 3 */
    cadastrar_pai(&s, "Carlos Lima", "carlos@email.com - Centro");     /* ID 4 */
    cadastrar_pai(&s, "Sofia Rocha", "sofia@email.com - Vila Nova");   /* ID 5 -> forca realloc! */
    printf("Pais cadastrados: %d (Capacidade atual: %d)\n\n", s.quantidade_pais, s.size_vet_pais);

    printf("=== 2. MATRIZ DE DISPONIBILIDADE 7x3 (F8) ===\n");
    /* Maria (ID 1) pode Segunda de Manha (0,0) e Sabado a Tarde (5,1) */
    alterar_matriz_disponibilidade(&s, 1, 0, 0, 1);
    alterar_matriz_disponibilidade(&s, 1, 5, 1, 1);

    /* Ana (ID 3) pode Quarta a Noite (2,2) e Sabado a Tarde (5,1 -> MATCH!) */
    alterar_matriz_disponibilidade(&s, 3, 2, 2, 1);
    alterar_matriz_disponibilidade(&s, 3, 5, 1, 1);

    int mapa[7][3];
    cruzar_disponibilidade(&s, 1, 3, mapa);
    printf("Cruzamento Maria x Ana (0=ninguem, 1=Maria, 2=Ana, 3=COMUM):\n");
    const char *dias[7] = {"Seg", "Ter", "Qua", "Qui", "Sex", "Sab", "Dom"};
    for (int i = 0; i < 7; i++) {
        printf("%s: [M:%d] [T:%d] [N:%d]\n", dias[i], mapa[i][0], mapa[i][1], mapa[i][2]);
    }

    printf("\n=== 3. CADASTRO, BUSCA E REMOCAO DE BRINQUEDOS (F1 e F7) ===\n");
    Data d_cad = {10, 12, 2026};
    cadastrar_brinquedo(&s, 1, "Bicicleta Aro 16", "foto.com/bike.jpg", "Com rodinhas", 9, d_cad);   /* ID 1 */
    cadastrar_brinquedo(&s, 1, "Lego Castelo", "foto.com/lego.jpg", "Completo 500 pecas", 10, d_cad);/* ID 2 */
    cadastrar_brinquedo(&s, 2, "Patinete Azul", "foto.com/pat.jpg", "Pequenos riscos", 7, d_cad);    /* ID 3 */
    cadastrar_brinquedo(&s, 3, "Jogo Detetive", "foto.com/det.jpg", "Caixa intacta", 8, d_cad);      /* ID 4 */
    cadastrar_brinquedo(&s, 4, "Bola Oficial", "foto.com/bola.jpg", "Nova", 10, d_cad);              /* ID 5 -> realloc! */

    printf("-> Busca por nome 'Lego' (F7):");
    listar_brinquedos_por_nome(&s, "Lego");

    int ret = remover_brinquedo(&s, 5);
    printf("\n-> Removendo Brinquedo ID 5 (disponivel): retorno = %d (Qtd agora: %d)\n",
           remover_brinquedo(&s, 5), s.quantidade_brinquedos);

    printf("\n=== 4. FILA DE INTERESSE, RECUSA E NEGOCIACAO (F2 e F3) ===\n");
    /* Joao (ID 2) e Ana (ID 3) entram na fila da Bicicleta (ID 1, dona Maria ID 1) */
    manifestacao_interesse(&s, 1, 2, d_cad); /* Proposta ID 1 (Joao, ordem 1) */
    manifestacao_interesse(&s, 1, 3, d_cad); /* Proposta ID 2 (Ana, ordem 2) */

    /* Maria escolhe Joao (Proposta 1), mas depois recusa -> Ana deve subir para ordem 1! */
    escolher_proposta(&s, 1, 1);
    recusar_proposta(&s, 1, 1);
    printf("Apos recusar Joao, propostas restantes: %d | Nova ordem da Ana na fila: %d\n",
           s.quantidade_propostas, s.propostas[0].ordem_fila);

    /* Agora Maria escolhe Ana (Proposta ID 2) */
    escolher_proposta(&s, 2, 1);

    Data d_ret = {11, 12, 2026};
    Data d_dev_1 = {13, 12, 2026};
    Data d_dev_2 = {14, 12, 2026};

    /* Ana propoe retirar Sabado (5) a Tarde (1) na Praca */
    enviar_proposta(&s, 2, 3, d_ret, d_dev_1, 5, 1, "Praca Central", d_ret);
    /* Maria contrapoe devolucao para 14/12 no Portao do Parque */
    enviar_proposta(&s, 2, 1, d_ret, d_dev_2, 5, 1, "Portao do Parque", d_ret);

    /* Maria aceita a proposta de Ana -> cria Emprestimo ID 1! */
    aceitar_proposta(&s, 2, 1, d_ret);
    printf("Tentativa de apagar Bicicleta enquanto EMPRESTADA (deve dar 0): %d\n",
           remover_brinquedo(&s, 1));

    printf("\n=== 5. DEVOLUCAO COM ATRASO E MULTA (F4 e F5) ===\n");
    /* Previsto era 14/12/2026, Ana devolve dia 17/12/2026 (3 dias de atraso -> R$ 15.00) */
    Data d_real = {17, 12, 2026};
    devolucao(&s, 1, d_real);

    printf("Emprestimo ID 1 -> Devolvido: %d | Dias atraso: %d | Multa: R$ %.2f\n",
           s.emprestimos[0].devolvido,
           s.emprestimos[0].dias_atraso,
           s.emprestimos[0].multa_atraso);

    printf("\n=== 6. HISTORICO PUBLICO COMPLETO (F6) ===\n");
    listar_historico(&s);

    salvar_sistema(&s);
    liberar_sistema(&s);

    printf("\nMemoria liberada com sucesso! Fim do teste.\n");

    Sistema s2;

    incializar_sistema(&s2);
    carregar_sistema(&s2);
    listar_brinquedos(&s2);
    listar_historico(&s2);
    liberar_sistema(&s2);

    printf("\nMemoria liberada com sucesso! Fim do teste 2.\n");
    return 0;
}