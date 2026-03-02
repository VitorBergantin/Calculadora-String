#ifndef PILHACH_H
#define PILHACH_H

typedef struct {
	int topo;
	int capacidade;
	char *info;
}PilhaCh;

PilhaCh* criarPilhaCh (int max);

int pilhaVaziaCh(PilhaCh *p);
	
char popCh (PilhaCh *p);

PilhaCh* liberarMemoriaPilhaCh(PilhaCh *p);

int pilhaCheiaCh(PilhaCh *p);

void pushCh(PilhaCh *p, char elem);

#endif
