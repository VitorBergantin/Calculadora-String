#include <stdio.h>
#include <stdlib.h>
#include "pilhaCh.h"

PilhaCh* criarPilhaCh (int max) {
	PilhaCh *p;
	p = (PilhaCh*) malloc(sizeof(PilhaCh));
	if (p != NULL) {
		p->info = (char*) malloc(max * sizeof(char));
		if (p->info == NULL)
			return NULL;//pilha n o criada?
		else{
			p->topo = -1;
			p->capacidade = max;
			return p; //pilha criada
		}
	} else {
		return NULL;
	}
}

int pilhaVaziaCh(PilhaCh *p) {
	if (p->topo == -1)
		return 1; //verdadeiro - pilha vazia
	else
		return 0; //falso pilha com elemento
	}
	
char popCh (PilhaCh *p) {
	if (pilhaVaziaCh(p)) {
		printf("Pilha vazia!\n");
		return '\0';
	}else {
		char elem = p->info[p->topo];
		p->topo--;
		return elem;
	}
}

PilhaCh* liberarMemoriaPilhaCh(PilhaCh *p) {
	free(p);
	return NULL;
}

int pilhaCheiaCh(PilhaCh *p) {
	if (p->topo == (p->capacidade - 1))
		return 1; //pilha cheia
	else
		return 0;
}

void pushCh(PilhaCh *p, char elem) {
	if (pilhaCheiaCh(p)) {
		printf("Pilha cheia");
	} else {
		p->topo++;
		p->info[p->topo] = elem;
	}
}
