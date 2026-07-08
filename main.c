#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>

typedef struct {
    char nome[50];
    char acronimo[5];
    int anoAdesao;
} PAIS;

typedef struct {
    float valorFacial;
    int ano;
    int quantidade;
    char emissor[50];
    char acronimo[5];
} MOEDA;

typedef struct {
    float valorFacial;
    int ano;
    int quantidade;
    char emissor[50];
    char metal[10];
    char evento[100];
    char acronimo[5];
} COMEMORATIVA;

void adicionarPais();
void consultarPais();
void adicionarReg();
void adicionarCome();
void registarPossui();
void listarPossui();
void listarAusentes();
void exportarRepetidas();
void importarFich();
void atualizarLista();


int main() {
	
	setlocale(LC_ALL, "Portuguese");
	
	int escolha;
	
	do {
		
		printf ("\n\n------------------- MENU -------------------\n");
		printf ("\n1. Definir paises emissores.\n");
		printf ("2. Consultar paises emissores.\n");
		printf ("3. Definir moedas regulares emitidas.\n");
		printf ("4. Definir moedas comemorativas emitidas.\n");
		printf ("5. Registar moedas possuidas pelo utilizador.\n");
		printf ("6. Listar moedas que o utilizador possui.\n");
		printf ("7. Listar moedas ausentes na coleção.\n");
		printf ("8. Exportar moedas repetidas.\n");
		printf ("9. Importar ficheiro de outro utilizador.\n");
		printf ("10. Atualizar lista de moedas existentes.\n");
		printf ("11. Sair.\n");
		
		printf ("\nEscolha uma opção: ");
		scanf ("%d", &escolha);
		printf ("\n");
		
		switch (escolha) {	
			case 1:
				adicionarPais();
				break;
			case 2:
				consultarPais();
				break;
			case 3:
				adicionarReg();
				break;
			case 4:
				adicionarCome();
				break;
			case 5:
				registarPossui();
				break;
			case 6:
				listarPossui();
				break;
			case 7:
				listarAusentes();
				break;
			case 8:
				exportarRepetidas();
				break;
			case 9:
				importarFich();
				break;
			case 10:
				atualizarLista();
				break;
			case 11:
				break;
			default:
				printf ("Introduza uma opção válida (entre 1 e 10): \n");
				scanf ("%d", &escolha);
				break;
		}
	}
	while (escolha!=11);
	
}

void adicionarPais() {
	
    PAIS paises;
    char linha[200];
    int resposta;

    printf("\nNome do país: ");
    scanf("%s", paises.nome);

    FILE *fich = fopen("paises.txt", "a+");
    if (fich == NULL) {
        printf("Erro ao abrir o ficheiro.\n");
        return;
    }
    
    int paisEncontrado = 0;
    while (fgets(linha, sizeof(linha), fich) != NULL) {
        if (strstr(linha, paises.nome) != NULL) {
            paisEncontrado = 1;
            break;
        }
    }

    if (paisEncontrado != 1) {
        printf("Acrónimo: ");
        scanf("%s", paises.acronimo);
        printf("Ano de adesão ao euro: ");
        scanf("%d", &paises.anoAdesao);

        fprintf(fich, "%s (%s) - Ano de adesão ao euro: %d\n", paises.nome, paises.acronimo, paises.anoAdesao);

        printf("\nPaís adicionado com sucesso.\n");
    } else {
    	int escolha;
        printf("\nPaís já adicionado.\n");
        printf ("1. Adicionar outro país.\n");
        printf ("2. Regressar ao MENU.\n");
        scanf ("%d", &escolha);
        	if (escolha==1) {
        		adicionarPais ();
			}
    }

    fclose(fich);
}

void consultarPais () {
	
	FILE *fich;
	char linha[200];
	fich = fopen ("paises.txt", "r");
	
	printf ("\nPaíses emissores: \n\n");
	
	if (fich == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
	}
	
		while (fgets(linha, sizeof(linha), fich) != NULL) {
		
        printf("%s", linha);
		}	
}

void adicionarReg() {
	
    FILE *fich;
    MOEDA moeda_regular;
    char linha[200];

    printf("\nValor facial da moeda: ");
    scanf("%f", &moeda_regular.valorFacial);

    printf("Ano de emissão da moeda: ");
    scanf("%d", &moeda_regular.ano);

    printf("Quantidade emitida: ");
    scanf("%d", &moeda_regular.quantidade);

    fflush(stdin);

    printf("Acrónimo país emissor: ");
    gets(moeda_regular.emissor);

    fich = fopen("moedasregulares.txt", "a+");

    if (fich == NULL) {
        printf("Erro ao abrir o ficheiro.\n");
        return;
    }

    while (fgets(linha, sizeof(linha), fich) != NULL) {
        char emissorExistente[100];
        int anoExistente, quantidadeExistente;

        if (sscanf(linha, "%s - %d - emitiu %d", emissorExistente, &anoExistente, &quantidadeExistente) == 3) {
            if (strcmp(emissorExistente, moeda_regular.emissor) == 0 && anoExistente == moeda_regular.ano && quantidadeExistente == moeda_regular.quantidade) {
                printf("\nJá existe uma moeda com os mesmos dados.\n");
                fclose(fich);
                return;
            }
        }
    }

    fprintf(fich, "%s - %d - emitiu %d moedas de %.2f EUR \n", moeda_regular.emissor, moeda_regular.ano, moeda_regular.quantidade, moeda_regular.valorFacial);

    fclose(fich);

    int resposta;

    printf("\n\n1. Adicionar outra moeda regular.\n");
    printf("2. Visualizar moedas regulares emitidas.\n");
    printf("3. Regressar ao MENU.\n");
    scanf("%d", &resposta);

    if (resposta == 1) {
        adicionarReg();
    }

    if (resposta == 2) {
        fich = fopen("moedasregulares.txt", "r");

        if (fich == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
        }

        while (fgets(linha, sizeof(linha), fich) != NULL) {
            printf("%s", linha);
        }

        fclose(fich);
    }
}

void adicionarCome() {
	
    FILE *fich;
    COMEMORATIVA moeda_c;
    char linha[200];

    printf("\nValor facial da moeda: ");
    scanf("%f", &moeda_c.valorFacial);

    printf("Ano de emissão da moeda: ");
    scanf("%d", &moeda_c.ano);

    printf("Quantidade emitida: ");
    scanf("%d", &moeda_c.quantidade);

    fflush(stdin);

    printf("Tipo de metal: ");
    gets(moeda_c.metal);

    printf("Evento comemorativo: ");
    gets(moeda_c.evento);

    printf("Acrónimo país emissor: ");
    gets(moeda_c.emissor);

    fich = fopen("moedascomemorativas.txt", "a+");

    if (fich == NULL) {
        printf("Erro ao abrir o ficheiro.\n");
        return;
    }

    while (fgets(linha, sizeof(linha), fich) != NULL) {
        char emissorExistente[100];
        int anoExistente, quantidadeExistente;
        char metalExistente[100];
        char eventoExistente[100];

        if (sscanf(linha, "%s - %d - emitiu %d moedas de %f EUR em %s da comemoração %s", emissorExistente, &anoExistente, &quantidadeExistente, &moeda_c.valorFacial, metalExistente, eventoExistente) == 6) {
            if (strcmp(emissorExistente, moeda_c.emissor) == 0 && anoExistente == moeda_c.ano && quantidadeExistente == moeda_c.quantidade && strcmp(metalExistente, moeda_c.metal) == 0 && strcmp(eventoExistente, moeda_c.evento) == 0) {
                printf("\nJá existe uma moeda com os mesmos dados.\n");
                fclose(fich);
                return;
            }
        }
    }

    fprintf(fich, "%s - %d - emitiu %d moedas de %.2f EUR em %s da comemoração %s\n", moeda_c.emissor, moeda_c.ano, moeda_c.quantidade, moeda_c.valorFacial, moeda_c.metal, moeda_c.evento);

    fclose(fich);

    int resposta;

    printf("\n\n1. Adicionar outra moeda comemorativa.\n");
    printf("2. Visualizar moedas comemorativas emitidas.\n");
    printf("3. Regressar ao MENU.\n");
    scanf("%d", &resposta);

    if (resposta == 1) {
        adicionarCome();
    }

    if (resposta == 2) {
        fich = fopen("moedascomemorativas.txt", "r");

        if (fich == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
        }

        while (fgets(linha, sizeof(linha), fich) != NULL) {
            printf("%s", linha);
        }

        fclose(fich);
    }
}

void registarPossui() {
	
    FILE *fich;
    
    int escolha;
    printf("Registar moeda regular (1) ou comemorativa (2)? ");
    scanf("%d", &escolha);

    if (escolha == 1) {
    	
        fich = fopen("moedaspossuidas.txt", "a+");
        
        if (fich == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
        }

        MOEDA moeda_reg;

        printf("\nMoeda regular:\n");
        
        fflush(stdin);
        
        printf("Acrónimo do país emissor: ");
        gets(moeda_reg.acronimo);
        
        printf ("Valor da moeda: ");
        scanf ("%f", &moeda_reg.valorFacial);

        printf("Quantidade possuída: ");
        scanf("%d", &moeda_reg.quantidade);

        fprintf(fich, "%s - moeda de %.2f EUR: %d\n", moeda_reg.acronimo, moeda_reg.valorFacial, moeda_reg.quantidade );

        fclose(fich);

    }
		else if (escolha == 2) {
			
        	fich = fopen("moedaspossuidas.txt", "a+");

        	if (fich == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
        	}

        	COMEMORATIVA moeda_c;

        	printf("\nMoeda comemorativa:\n");
        
        	fflush(stdin);
        
        	printf("Acrónimo do país emissor: ");
        	gets(moeda_c.acronimo);
        
        	printf ("Valor facial da moeda: ");
        	scanf ("%f", &moeda_c.valorFacial);
        
        	printf ("Ano de emissão: ");
        	scanf ("%d", &moeda_c.ano);
			
			fflush(stdin);
		
			printf ("Indique o evento comemorativo: ");
        	gets (moeda_c.evento);
        
        	printf("Quantidade possuída: ");
        	scanf("%d", &moeda_c.quantidade);
        

        	fprintf(fich, "%s - %d - moeda de %.2f EUR - %s: %d\n", moeda_c.acronimo, moeda_c.ano, moeda_c.valorFacial, moeda_c.evento, moeda_c.quantidade);

        	fclose(fich);  
    	}
    
    int resposta;

    printf("\n\n1. Continuar a registar.\n");
    printf("2. Regressar ao MENU.\n");
    scanf("%d", &resposta);

    if (resposta == 1) {
        registarPossui();
    }
}

void listarPossui() {
	
	FILE *fich;
	char linha[200];
	
	fich = fopen ("moedaspossuidas.txt", "r");
	
	if (fich == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
	}
	
	while (fgets(linha, sizeof(linha), fich) != NULL) {
		
        printf("%s", linha);
	}	

}

void listarAusentes() {
	
    FILE *fich1, *fich2;
    char linha1[200], linha2[200];
    char linhasPossuidas[1000][200];

    fich1 = fopen("moedastodas.txt", "r");
    fich2 = fopen("moedaspossuidas.txt", "r");

    if (fich1 == NULL || fich2 == NULL) {
        printf("Erro ao abrir um dos ficheiros.");
        return;
    }

    int numLinhasPossuidas = 0;

    while (fgets(linha2, sizeof(linha2), fich2) != NULL && numLinhasPossuidas < 1000) {
        char *ptr = strchr(linha2, ':');
        if (ptr != NULL) {
            *ptr = '\0';
        }
        strcpy(linhasPossuidas[numLinhasPossuidas], linha2);
        numLinhasPossuidas++;
    }

    fclose(fich2);

    while (fgets(linha1, sizeof(linha1), fich1) != NULL) {
    	
        linha1[strcspn(linha1, "\n")] = '\0'; 

        int x = 0;
		int i;
        for (i = 0; i < numLinhasPossuidas; i++) {
            if (strcmp(linha1, linhasPossuidas[i]) == 0) {
                x = 1;
                break;
            }
        }

        if (x != 1) {
            printf("%s\n", linha1);
        }
    }

    fclose(fich1);
}

void exportarRepetidas() {
	
    FILE *fich1, *fich2;
    char linha[200];

    fich1 = fopen("moedaspossuidas.txt", "r");
    fich2 = fopen("moedasrepetidas.txt", "w+");

    if (fich1 == NULL || fich2 == NULL) {
        perror("Erro ao abrir um dos ficheiros");
        return;
    }
	
    while (fgets(linha, sizeof(linha), fich1) != NULL) {
    	
        char *doisPontos = strchr(linha, ':');

        if (doisPontos != NULL) {
            *doisPontos = '\0';
            char *ptr = doisPontos + 1;

            int nRepetidas;
            if (sscanf(ptr, "%d", &nRepetidas) == 1) {
                if (nRepetidas > 1) {
                    fprintf(fich2, "%s: %d\n", linha, nRepetidas - 1);
            	}
        	}
    	}
	}
	
    fclose(fich1);
    fclose(fich2);
	
	printf ("As moedas repetidas foram exportadas com sucesso.\n");
	
    int resposta;

    printf("\n\n1. Apresentar moedas repetidas repetidas.\n");
    printf("2. Regressar ao MENU.\n");
    scanf("%d", &resposta);

    if (resposta == 1) {
        printf("\n");
        
        FILE *ficheiro;
        char linha[100];

        ficheiro = fopen("moedasrepetidas.txt", "r");

        if (ficheiro == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
        }

        while (fgets(linha, sizeof(linha), ficheiro) != NULL) {
		
        printf("%s", linha);
        }
	
	fclose(ficheiro);
		
	}	   
}

void importarFich() {
	
    FILE *fich1, *fich2;
    char nomeFicheiro[100];
    char linha1[100], linha2[100];

    printf("Nome do ficheiro a ser importado: ");
    scanf("%s", nomeFicheiro);

    fich1 = fopen(nomeFicheiro, "r");
    fich2 = fopen("moedasrepetidas.txt", "r");

    if (fich1 == NULL || fich2 == NULL) {
        printf("Erro ao abrir os ficheiros.\n");
        return;
    }

    char moedasFich1[1000][200];
    char moedasFich2[1000][200];
    int numMoedasFich1 = 0, numMoedasFich2 = 0;

    while (fgets(linha1, sizeof(linha1), fich1) != NULL) {
    	
        char *doisPontos = strchr(linha1, ':');

        if (doisPontos != NULL) {
            *doisPontos = '\0';
            strcpy(moedasFich1[numMoedasFich1], linha1);
            numMoedasFich1++;
        }
    }

    while (fgets(linha2, sizeof(linha2), fich2) != NULL) {
        char *doisPontos = strchr(linha2, ':');

        if (doisPontos != NULL) {
            *doisPontos = '\0';
            strcpy(moedasFich2[numMoedasFich2], linha2);
            numMoedasFich2++;
        }
    }

    int i;
    int j;

    printf("\nMoedas úteis para a coleção:\n\n");

    for (i = 0; i < numMoedasFich1; i++) {
        int x = 0;
        for (j = 0; j < numMoedasFich2; j++) {
            if (strcmp(moedasFich1[i], moedasFich2[j]) == 0) {
                x = 1;
                break;
            }
        }
        if (x != 1) {
            printf("%s\n", moedasFich1[i]);
        }
    }

    fclose(fich1);
    fclose(fich2);
    
}

void atualizarLista() {
	
	FILE *fich;
    char linha[100];
	int escolha;
	
	printf("Atualizar lista: Moeda regular (1) ou comemorativa (2): ");
	scanf("%d", &escolha);

    if (escolha == 1) {
    	
        fich = fopen("moedastodas.txt", "a+");
        
        if (fich == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
        }

        MOEDA moeda_reg;

        printf("\nMoeda regular:\n");
        
        fflush(stdin);
        
        printf("Acrónimo do país emissor: ");
        gets(moeda_reg.acronimo);
        
        printf ("Valor da moeda: ");
        scanf ("%f", &moeda_reg.valorFacial);
        
        fprintf(fich, "%s - moeda de %.2f EUR\n", moeda_reg.acronimo, moeda_reg.valorFacial );

        fclose(fich);

    } else if (escolha == 2) {
    	
        fich = fopen("moedastodas.txt", "a+");

        if (fich == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return;
        }
	
      		COMEMORATIVA moeda_c;

        	printf("\nMoeda comemorativa:\n");
        
        	fflush(stdin);
        
        	printf("Acrónimo do país emissor: ");
        	gets(moeda_c.acronimo);
        
        	printf ("Valor facial da moeda: ");
        	scanf ("%f", &moeda_c.valorFacial);
        
        	printf ("Ano de emissão: ");
        	scanf ("%d", &moeda_c.ano);
        	
			fflush(stdin);
		
			printf ("Indique o evento comemorativo: ");
        	gets (moeda_c.evento);

        	fprintf(fich, "%s - %d - moeda de %.2f EUR - %s\n", moeda_c.acronimo, moeda_c.ano, moeda_c.valorFacial, moeda_c.evento);

        fclose(fich);   
    }
	
}	

