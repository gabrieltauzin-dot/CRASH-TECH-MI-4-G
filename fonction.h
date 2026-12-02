#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"structure.h"
#define TAILLE 20

int max(int a,int b);
void videBuffer();

Annee creeAnnee();
void year_data(FILE *fichier, Annee tab[TAILLE]);

Chainon* creeChainon(StatAge a);
StatAge creeSA(int age);
Chainon* ajouterCTrier(Chainon* lstSA, StatAge sa);
Chainon* trouverC(Chainon* lst, int age);
StatAge incremente(Donnee d, StatAge a);
void pyramide(Chainon* lst);
void AGE_DATA(FILE *fichier);



