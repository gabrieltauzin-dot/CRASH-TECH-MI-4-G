
#include<stdio.h>
#include<stdlib.h>
#include"structure.h"
#include"fonction.h"
#define TAILLE 20
int main(int argc, char** argv){
	if (argv[0]=="YEAR_DATA"){
		FILE * f= fopen("cy_crash_tech_big_shuffled.csv","r");
		if (f==NULL){
		printf("CONNARD");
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
