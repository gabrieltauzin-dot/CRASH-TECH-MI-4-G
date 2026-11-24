#include<stdio.h>
#include<stdlib.h>
#include"structure.h"

typedef struct{
	int annee;
	int type;
	int genre;
	int naissance;
}Donnee;

Chainon* creeChainon(StatAge a){
	Chainon* nouveau = malloc(sizeof(StatAge));
	nouveau->elmt = a;
	nouveau->suivant = NULL;
}

StatAge incremente(Donnee d, StatAge a){
	a.total+=1;
	switch(d.type){
		case 1 : 
			a.conducteur++;
			break;
		case 2 : 
			a.passager++;
			break;
		case 3 : 
			a.pieton++;
			break;
		default :
			break;
	}
	switch(d.genre){
		case 1 : 
			a.homme++;
			break;
		case 2 :
			a.femme++;
			break;
		default :
			a.nonSpecifie++;
			break;
	}
	
}

void AGE_DATA(FILE *fichier){
	char tmp[1000];
	fgets(tmp,999,fichier);
	int vide;
	Donnee qq;
	liste 
	while(fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d"), &qq.annee, &vide, &vide, &qq.type, &vide, &qq.genre, &qq.naissance, &vide){
		int age = qq.annee - qq.naissance;
		
	}
}









