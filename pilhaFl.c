#include <stdio.h>
#include <stdlib.h>
#include "PILHAFL.H"

PilhaFl* criarPilhaFl (int max) {
	PilhaFl *p;
	p = (PilhaFl*) malloc(sizeof(PilhaFl));
	if (p != NULL) {
		p->info = (float*) malloc(max * sizeof(float));
		if (p->info == NULL)
			return NULL;  //pilha n o criada?
		else{
			p->topo = -1;
			p->capacidade = max;
			return p; //pilha criada
		}
	} else {
		return NULL;
	}
}

int pilhaVaziaFl(PilhaFl *p) {
	if (p->topo == -1)
		return 1; //verdadeiro - pilha vazia
	else
		return 0; //falso pilha com elemento
	}
	
float popFl (PilhaFl *p) {
	if (pilhaVaziaFl(p)) {
		printf("Pilha vazia!\n");
		return '\0';
	}else {
		float elem = p->info[p->topo];
		p->topo--;
		return elem;
	}
}

PilhaFl* liberarMemoriaPilhaFl(PilhaFl *p) {
	free(p);
	return NULL;
}

int pilhaCheiaFl(PilhaFl *p) {
	if (p->topo == (p->capacidade - 1))
		return 1; //pilha cheia
	else
		return 0;
}

void pushFl(PilhaFl *p, float elem) {
	if (pilhaCheiaFl(p)) {
		printf("Pilha cheia");
	} else {
		p->topo++;
		p->info[p->topo] = elem;
	}
}
