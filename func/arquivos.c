//
// Created by luismacedo on 06/12/2026.
//

#include "arquivos.h"

#include <stdio.h>
#include <stdlib.h>

int salvar_pais(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("pais.bin", "wb");

    if (arq == NULL) {
        return 0;
    }

    if (fwrite(&s->quantidade_pais, sizeof(int), 1, arq) != 1 ||
        fwrite(&s->proximo_id_pai, sizeof(int), 1, arq) != 1) {
        fclose(arq);
        return 0;
        }

    if (s->quantidade_pais > 0) {
        if (fwrite(s->pais, sizeof(Pai), (size_t)s->quantidade_pais, arq) != (size_t)s->quantidade_pais) {
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

int carregar_pais(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("pais.bin", "rb");
    if (arq == NULL) {
        return 0;
    }

    int qtd = 0;
    int prox_id = 1;

    if (fread(&qtd, sizeof(int), 1, arq) != 1 ||
        fread(&prox_id, sizeof(int), 1, arq) != 1 ||
        qtd < 0 || prox_id < 1) {
        fclose(arq);
        return 0;
        }

    if (qtd > s->size_vet_pais) {
        Pai *tmp = realloc(s->pais, (size_t)qtd * sizeof(Pai));
        if (tmp == NULL) {
            fclose(arq);
            return 0;
        }
        s->pais = tmp;
        s->size_vet_pais = qtd;
    }

    if (qtd > 0) {
        if (fread(s->pais, sizeof(Pai), (size_t)qtd, arq) != (size_t)qtd) {
            fclose(arq);
            return 0;
        }
    }

    s->quantidade_pais = qtd;
    s->proximo_id_pai = prox_id;

    fclose(arq);
    return 1;
}

int salvar_brinquedos(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("brinquedos.bin", "wb");

    if (arq == NULL) {
        return 0;
    }

    if (fwrite(&s->quantidade_brinquedos, sizeof(int), 1, arq) != 1 ||
        fwrite(&s->proximo_id_brinquedo, sizeof(int), 1, arq) != 1) {
        fclose(arq);
        return 0;
        }

    if (s->quantidade_brinquedos > 0) {
        if (fwrite(s->brinquedos, sizeof(Brinquedo), (size_t)s->quantidade_brinquedos, arq) != (size_t)s->quantidade_brinquedos) {
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

int carregar_brinquedos(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("brinquedos.bin", "rb");
    if (arq == NULL) {
        return 0;
    }

    int qtd = 0;
    int prox_id = 1;

    if (fread(&qtd, sizeof(int), 1, arq) != 1 ||
        fread(&prox_id, sizeof(int), 1, arq) != 1 ||
        qtd < 0 || prox_id < 1) {
        fclose(arq);
        return 0;
        }

    if (qtd > s->size_vet_brinquedos) {
        Brinquedo *tmp = realloc(s->brinquedos, (size_t)qtd * sizeof(Brinquedo));
        if (tmp == NULL) {
            fclose(arq);
            return 0;
        }
        s->brinquedos = tmp;
        s->size_vet_brinquedos = qtd;
    }

    if (qtd > 0) {
        if (fread(s->brinquedos, sizeof(Brinquedo), (size_t)qtd, arq) != (size_t)qtd) {
            fclose(arq);
            return 0;
        }
    }

    s->quantidade_brinquedos = qtd;
    s->proximo_id_brinquedo = prox_id;

    fclose(arq);
    return 1;
}

int salvar_propostas(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("propostas.bin", "wb");

    if (arq == NULL) {
        return 0;
    }

    if (fwrite(&s->quantidade_propostas, sizeof(int), 1, arq) != 1 ||
        fwrite(&s->proximo_id_proposta, sizeof(int), 1, arq) != 1) {
        fclose(arq);
        return 0;
        }

    if (s->quantidade_propostas > 0) {
        if (fwrite(s->propostas, sizeof(Proposta), (size_t)s->quantidade_propostas, arq) != (size_t)s->quantidade_propostas) {
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

int carregar_propostas(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("propostas.bin", "rb");
    if (arq == NULL) {
        return 0;
    }

    int qtd = 0;
    int prox_id = 1;

    if (fread(&qtd, sizeof(int), 1, arq) != 1 ||
        fread(&prox_id, sizeof(int), 1, arq) != 1 ||
        qtd < 0 || prox_id < 1) {
        fclose(arq);
        return 0;
        }

    if (qtd > s->size_vet_propostas) {
        Proposta *tmp = realloc(s->propostas, (size_t)qtd * sizeof(Proposta));
        if (tmp == NULL) {
            fclose(arq);
            return 0;
        }
        s->propostas = tmp;
        s->size_vet_propostas = qtd;
    }

    if (qtd > 0) {
        if (fread(s->propostas, sizeof(Proposta), (size_t)qtd, arq) != (size_t)qtd) {
            fclose(arq);
            return 0;
        }
    }

    s->quantidade_propostas = qtd;
    s->proximo_id_proposta = prox_id;

    fclose(arq);
    return 1;
}

int salvar_emprestimos(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("emprestimos.bin", "wb");

    if (arq == NULL) {
        return 0;
    }

    if (fwrite(&s->quantidade_emprestimos, sizeof(int), 1, arq) != 1 ||
        fwrite(&s->proximo_id_emprestimo, sizeof(int), 1, arq) != 1) {
        fclose(arq);
        return 0;
        }

    if (s->quantidade_emprestimos > 0) {
        if (fwrite(s->emprestimos, sizeof(Emprestimo), (size_t)s->quantidade_emprestimos, arq) != (size_t)s->quantidade_emprestimos) {
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

int carregar_emprestimos(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("emprestimos.bin", "rb");
    if (arq == NULL) {
        return 0;
    }

    int qtd = 0;
    int prox_id = 1;

    if (fread(&qtd, sizeof(int), 1, arq) != 1 ||
        fread(&prox_id, sizeof(int), 1, arq) != 1 ||
        qtd < 0 || prox_id < 1) {
        fclose(arq);
        return 0;
        }

    if (qtd > s->size_vet_emprestimos) {
        Emprestimo *tmp = realloc(s->emprestimos, (size_t)qtd * sizeof(Emprestimo));
        if (tmp == NULL) {
            fclose(arq);
            return 0;
        }
        s->emprestimos = tmp;
        s->size_vet_emprestimos = qtd;
    }

    if (qtd > 0) {
        if (fread(s->emprestimos, sizeof(Emprestimo), (size_t)qtd, arq) != (size_t)qtd) {
            fclose(arq);
            return 0;
        }
    }

    s->quantidade_emprestimos = qtd;
    s->proximo_id_emprestimo = prox_id;

    fclose(arq);
    return 1;
}

int salvar_historico(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("historico.bin", "wb");

    if (arq == NULL) {
        return 0;
    }

    if (fwrite(&s->quantidade_historico, sizeof(int), 1, arq) != 1 ||
        fwrite(&s->proximo_id_historico, sizeof(int), 1, arq) != 1) {
        fclose(arq);
        return 0;
        }

    if (s->quantidade_historico > 0) {
        if (fwrite(s->historico, sizeof(Historico), (size_t)s->quantidade_historico, arq) != (size_t)s->quantidade_historico) {
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

int carregar_historico(Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    FILE *arq = fopen("historico.bin", "rb");
    if (arq == NULL) {
        return 0;
    }

    int qtd = 0;
    int prox_id = 1;

    if (fread(&qtd, sizeof(int), 1, arq) != 1 ||
        fread(&prox_id, sizeof(int), 1, arq) != 1 ||
        qtd < 0 || prox_id < 1) {
        fclose(arq);
        return 0;
        }

    if (qtd > s->size_vet_historicos) {
        Historico *tmp = realloc(s->historico, (size_t)qtd * sizeof(Historico));
        if (tmp == NULL) {
            fclose(arq);
            return 0;
        }
        s->historico = tmp;
        s->size_vet_historicos = qtd;
    }

    if (qtd > 0) {
        if (fread(s->historico, sizeof(Historico), (size_t)qtd, arq) != (size_t)qtd) {
            fclose(arq);
            return 0;
        }
    }

    s->quantidade_historico = qtd;
    s->proximo_id_historico = prox_id;

    fclose(arq);
    return 1;
}

int salvar_sistema( Sistema *s) {

    if (s == NULL) {
        return 0;
    }

    if (!salvar_pais(s)) {
        return 0;
    }
    if (!salvar_brinquedos(s)) {
        return 0;
    }
    if (!salvar_propostas(s)) {
        return 0;
    }
    if (!salvar_emprestimos(s)) {
        return 0;
    }
    if (!salvar_historico(s)) {
        return 0;
    }

    return 1;
}

int carregar_sistema(Sistema *s) {
    if (s == NULL) {
        return 0;
    }

    if (!carregar_pais(s)) {
        return 0;
    }
    if (!carregar_brinquedos(s)) {
        return 0;
    }
    if (!carregar_propostas(s)) {
        return 0;
    }
    if (!carregar_emprestimos(s)) {
        return 0;
    }
    if (!carregar_historico(s)) {
        return 0;
    }

    return 1;
}