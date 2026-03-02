#include <stdio.h>
#include <stdlib.h>
#include "FILACI.H"

FilaCI* criarFilaCI(int qtd) {
    FilaCI *f;
    f = (FilaCI*) malloc(sizeof(FilaCI));
    if (f != NULL) {
        f->elem = (Elemento*) malloc(qtd * sizeof(Elemento));
        if (f->elem != NULL){
            f->inicio = 0;
            f->fim = -1;
            f->qtdAtual = 0;
            f->capacidade = qtd;
            return f;
        }
    } else
        return NULL;
}

int filaCheiaCI(FilaCI *fila){
	if (fila->qtdAtual == fila->capacidade)
    	return 1;
	else
    	return 0;
}

int enfileirarCI(FilaCI *fila, TipoDado tipo, int num, char op){
    if (filaCheiaCI(fila)){
        printf("Fila cheia.\n");
        return 0;
    }
    fila->fim = (fila->fim + 1) % fila->capacidade;
    
    if (tipo == TIPO_INT) {
        fila->elem[fila->fim].tipo = TIPO_INT;
        fila->elem[fila->fim].valor_char = '\0';
        fila->elem[fila->fim].valor_int = num;
    } else {
        fila->elem[fila->fim].tipo = TIPO_CHAR;
        fila->elem[fila->fim].valor_char = op;
        fila->elem[fila->fim].valor_int = 0;
    }
    fila->qtdAtual++;
    return 1;
}

int filaVaziaCI(FilaCI *fila) {
    if (fila->qtdAtual == 0)
        return 1;
    else
        return 0;
}

Elemento desenfileirarCI(FilaCI *fila) {
    Elemento removido;  //precisa ser do tipo elemento para
                        //que funcione para int e char
    removido.tipo = TIPO_CHAR;
    removido.valor_char = '\0';
    removido.valor_int = 0;

    if (fila->qtdAtual == 0) {
        printf("Fila vazia.\n");
        return removido;
    }
    
    removido = fila->elem[fila->inicio];

    fila->inicio = (fila->inicio + 1) % fila->capacidade; //avança a fila
    fila->qtdAtual--;

    if (fila->qtdAtual == 0) {  //fila vazia
        fila->inicio = 0;
        fila->fim = -1;
    }
    return removido;
}

FilaCI* liberarMemoriaFilaCI(FilaCI *fila) {
    free(fila);
    return NULL;
}
