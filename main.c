#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"structure.h"
#include"fonction.h"
#define TAILLE 20
int main(int argc, char** argv){
	printf("%s\n",argv[1]);
	if (!strcmp(argv[1],"YEAR_DATA")){
		printf("§§§\n");
		FILE * f= fopen("cy_crash_tech_big_shuffled.csv","r");
		if (f==NULL){
			printf("ERREUR");
			exit(1);
		}
		Annee tab[TAILLE];
		for (int i=0;i<TAILLE;i++){
			tab[i]=creeAnnee();
		}
		year_data(f,tab);
	}
	return 0;
}
