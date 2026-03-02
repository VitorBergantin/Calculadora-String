#ifndef PILHAFL_H
#define PILHAFL_H

typedef struct {
	int topo;
	int capacidade;
	float *info;
}PilhaFl;

PilhaFl* criarPilhaFl (int max);

int pilhaVaziaFl(PilhaFl *p);
	
float popFl (PilhaFl *p);

PilhaFl* liberarMemoriaPilhaFl(PilhaFl *p);

int pilhaCheiaFl(PilhaFl *p);

void pushFl(PilhaFl *p, float elem);

#endif
