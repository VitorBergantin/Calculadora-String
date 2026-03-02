#include <stdio.h>
#include <stdlib.h> //malloc
#include <string.h> //fgets()
#include <ctype.h> //isdigit()
#include "pilhaCh.h"
#include "filaCI.h"
#include "pilhaFl.h"
#include <math.h>

//trabalho de estruturas de dados: calculadora de expressoes algébricas
//Trabalho feito por: Vitor Bergantin 25006595 e William Walter 25005201

void perguntaExpressao(char *expressao) {
    do {
        printf("Digite sua expressao a ser resolvida: ");
        fgets(expressao, 50, stdin);
        
        expressao[strcspn(expressao, "\n")] = '\0';  //só pra remover o \n do final

    } while (sistemaAntiAntas(expressao) != 0);
}

void removeEspacoBranco(char *expressao) {
    int i=0, j=0;
    while (expressao[i] != '\0') {
        if (expressao[i] != ' ') {    //copiando apenas se for caractere (copia por cima dos espaços, até pq espaço não serve de nada)
        	expressao[j] = expressao[i];
        	j++;
		}
        i++;
    }
    expressao[j] = '\0';
}

int sistemaAntiAntas (char *expressao) {
	int ParAberto=0, ParFechado=0;
	int erroParAberto=0;
	int funcao=0;
	int i=0;
	int parAtual=0;	
	
	removeEspacoBranco(expressao);
	while(expressao[i] != '\0') {

		if (expressao[i]=='(')  		//checando se os parenteses estão certos
			ParAberto+=1;
		if (expressao[i]==')')
			ParFechado+=1;
		if (strchr("+-/*^", expressao[i])) 
			funcao=1;
		if (expressao[i]==')' && ParAberto==0)
			erroParAberto=1;
			
		if (expressao[i] == '(')
			parAtual = 1;
		if (expressao[i] == ')')
			parAtual = 2;
			
		if (expressao[i]=='/' && expressao[i+1]=='0') {
			printf("VOCE NAO PODE DIVIDIR POR ZERO, PESTE!!\n");
			return 1;
		}
		if (isdigit(expressao[i]) == 0 && !(strchr("+-/*^()", expressao[i]))) {
			printf("Nao digite caracteres especiais, este programa nao aceitara, ce ta entendendo?\n");
			return 1;
		}
		if ((expressao[i]=='+' && strchr("+-/*^", expressao[i+1])) ||
     		(expressao[i]=='-' && strchr("+-/*^", expressao[i+1])) ||
     		(expressao[i]=='*' && strchr("+-/*^", expressao[i+1])) ||
     		(expressao[i]=='/' && strchr("+-/*^", expressao[i+1])) ||
     		(expressao[i]=='^' && strchr("+-/*^", expressao[i+1])) ) {
    		printf("Este programa nao aceita repeticoes de operadores como '++', tente novamente\n");
    		return 1;
		}
		
		i++;
	}
    if (strlen(expressao) < 3) {
        printf("Expressao muito curta!\n");
        return 1;
    }
    if (erroParAberto) {
    	printf("Voce nao pode fechar parentese antes de abrir!\n");
    	return 1;
	}
	if (ParAberto>ParFechado || ParFechado>ParAberto) {
		printf("Ha parenteses abertos ou em excesso dentro da expressao!\n");
		return 1;
	}
	if (funcao==0) {
		printf("Nao ha operadores matematicos inseridos em sua expressao!\n");
		return 1;
	}
	if (strchr("+-/*^(", expressao[i-1])) {
		printf("Seu programa termina com algum elemento invalido, deveria terminar com: numeros ou fim de parentese\n");
		return 1;
	}
	if (parAtual == 1) {
		printf("\nSeu programa termina com um par aberto, tente de novo espertinho\n");
		return 1;
	}
	return 0;
}

int tamanhoExpressao(char *expressao) {
	int cont=0, i=0;
	
	while (expressao[i]!='\0') {
		cont++;
		i++;
	}
	return cont;
}

FilaCI* formacaoFilaEntrada (char *expressao, int tamFila) {
    int i = 0, substituto = 0, lendoNumero = 0, negativo = 0;
    FilaCI *fila;
    fila = criarFilaCI(tamFila);

    while (expressao[i] != '\0') {

        if ((i == 0 && expressao[i] == '-') || (expressao[i] == '-' && expressao[i-1] == '(')) {
    		negativo = 1;
    		i++;
    		continue;
		}
        // Ignora o '-' do número negativo
        if (negativo && expressao[i] == '-') {
            i++;
            continue;
        }

        if (isdigit(expressao[i])) {
            substituto = substituto * 10 + (expressao[i] - '0');
            lendoNumero = 1;
        } else {
            if (lendoNumero) {
                if (negativo) {
                    substituto *= -1;
                    negativo = 0;
                }
                enfileirarCI(fila, TIPO_INT, substituto, '\0');
                substituto = 0;
                lendoNumero = 0;
            }

            if (strchr("+-/*^()", expressao[i])) {
                enfileirarCI(fila, TIPO_CHAR, 0, expressao[i]);
            }
        }
        i++;
    }

    if (lendoNumero) {
        if (negativo)
            substituto *= -1;
        enfileirarCI(fila, TIPO_INT, substituto, '\0');
    }
    return fila;
}

int precedencia(char op) {
    switch(op) {
        case '+': case '-': 
			return 1;
        case '*': case '/': 
			return 2;
        case '^': 
			return 3;
        default: 
			return 0;
    }
}

FilaCI* posFixacao(FilaCI *filaExp, PilhaCh *operadores, int tamFila) {
    FilaCI *filaFinal = criarFilaCI(tamFila);
    Elemento valor;
    char verificador, opAux;

    while (!filaVaziaCI(filaExp)) {
        valor = desenfileirarCI(filaExp);

        if (valor.tipo == TIPO_INT) {
            enfileirarCI(filaFinal, TIPO_INT, valor.valor_int, '\0');
        } 
        else {
            verificador = valor.valor_char;

            if (verificador == '(') {
                pushCh(operadores, verificador);
            }
            else if (verificador == ')') {
                opAux = popCh(operadores);
                while (opAux != '(') {
                    enfileirarCI(filaFinal, TIPO_CHAR, 0, opAux);
                    opAux = popCh(operadores);
                }
            }
            else {
                while (!pilhaVaziaCh(operadores) && precedencia(operadores->info[operadores->topo]) >= precedencia(verificador)) {
                	opAux = popCh(operadores);
                    enfileirarCI(filaFinal, TIPO_CHAR, 0, opAux);
                }
                pushCh(operadores, verificador);
            }
        }
    }

    // Desempilha operadores restantes
    while (!pilhaVaziaCh(operadores)) {
    	opAux = popCh(operadores);
        enfileirarCI(filaFinal, TIPO_CHAR, 0, opAux);
    }

    return filaFinal;
}

void mostrarFilaCI(FilaCI *fila) {  //só para printar tudo
	int k;
    for (k = 0; k < fila->qtdAtual; k++) {
        int idx = (fila->inicio + k) % fila->capacidade;
        if (fila->elem[idx].tipo == TIPO_INT)
            printf("%d, ", fila->elem[idx].valor_int);
        else
            printf("%c, ", fila->elem[idx].valor_char);
    }
}

PilhaFl* calculoFinal(FilaCI *filaFinal, int tam) {
	float num1, num2;
	char operador;
	PilhaFl *pilhaFinal;
	
	pilhaFinal = criarPilhaFl(tam);
	
	while(!filaVaziaCI(filaFinal)) {
		if (filaFinal->elem[filaFinal->inicio].tipo == TIPO_INT) {
			num1 = desenfileirarCI(filaFinal).valor_int;
			pushFl(pilhaFinal, num1);
		} else {
			operador = desenfileirarCI(filaFinal).valor_char;
			switch (operador) {
				case '+': 
					num2 = popFl(pilhaFinal);
					num1 = popFl(pilhaFinal);
					pushFl(pilhaFinal, num1+num2);
					break;
				case '-': 
					num2 = popFl(pilhaFinal);
					num1 = popFl(pilhaFinal);
					pushFl(pilhaFinal, num1-num2);
					break;
				case '*': 
					num2 = popFl(pilhaFinal);
					num1 = popFl(pilhaFinal);
					pushFl(pilhaFinal, num1*num2);
					break;
				case '/': 
					num2 = popFl(pilhaFinal);
					num1 = popFl(pilhaFinal);
					if (num2==0) {
						printf("ISSO EH UMA DIVISAO POR ZERO??? SAI DAQUI MEU");
						return NULL;
					} else {
						pushFl(pilhaFinal, num1/num2);
						break;
					}
				case '^': 
					num2 = popFl(pilhaFinal);
					num1 = popFl(pilhaFinal);
					pushFl(pilhaFinal, pow(num1, num2));
					break;
			}
		}
	}
	return pilhaFinal;
}

int	continuarPrograma () {
	char resposta='\0';
	int correto=0;
	
	while (correto==0) {
		printf("\n\nGostaria de fazer outra conta? s ou n?\n");
		scanf(" %c", &resposta);
		
		if (resposta != 'S' && resposta != 's' && resposta != 'n' && resposta != 'N') 
			printf("\nEste programa aceita apenas SIM ou NAO\n");
		else {
			if(resposta == 'S' || resposta == 's') {
				correto = 1;
				
				return 1;
			}
			if (resposta == 'N' || resposta == 'n') {
				correto = 1;
				return 0;
			}
		}
	}
}

int main () {
	
	int repetir = 1;
	char expressao[50];
	int tamanho;
	
	while (repetir) {

		FilaCI *filaInicial, *filaFinal;
		PilhaCh *operadores;
		PilhaFl *resultado;
		
		perguntaExpressao(expressao);
		tamanho = tamanhoExpressao(expressao);
		filaInicial = formacaoFilaEntrada(expressao, tamanho);
		
		printf("\nFila inicial:\n");
		mostrarFilaCI(filaInicial);
		
		operadores = criarPilhaCh(tamanho);
		filaFinal = posFixacao(filaInicial, operadores, tamanho);
		
		printf("\n\nFila final:\n");
		mostrarFilaCI(filaFinal);
		
		resultado = calculoFinal(filaFinal, tamanho);
		printf("\n\nResultado Final:\n");
		printf("%.2f", popFl(resultado));
		
		
		liberarMemoriaPilhaCh(operadores);
		liberarMemoriaFilaCI(filaInicial);
		liberarMemoriaFilaCI(filaFinal);
		liberarMemoriaPilhaFl(resultado);
		
		repetir = continuarPrograma();
	}
	
	return 0;
}

