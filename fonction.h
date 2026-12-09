#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"structure.h"
#define TAILLE 20

int max(int a,int b);
int min(int a,int b);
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

Arbre* creerArbre(char * cle);
Arbre* rotationGauche(Arbre* a);
Arbre* rotationDroite(Arbre* a);
Arbre* doubleRotaG(Arbre* a);
Arbre* doubleRotaD(Arbre* a);
Arbre* equilibrerAVL(Arbre* a);
Arbre* insertionAVL(Arbre* a, char * cle, int *h,Arbre** recup);


void ajouterVictime( Vehicule* v, int age, int type, int genre, int gravite);
Vehicule* ajouterVehicule(Arbre* a, int id, int trajet);
Arbre* rechercher(Arbre* a, char * elmt);
char* texteTrajet(int purpose);
char* texteGenre(int genre);
char* texteGravite(int gravite);
void afficherAccident(Arbre* accident);
void crash_data(FILE * fichier);
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"structure.h"
#define TAILLE 20

int max(int a,int b);
int min(int a,int b);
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

Arbre* creerArbre(char * cle);
Arbre* rotationGauche(Arbre* a);
Arbre* rotationDroite(Arbre* a);
Arbre* doubleRotaG(Arbre* a);
Arbre* doubleRotaD(Arbre* a);
Arbre* equilibrerAVL(Arbre* a);
Arbre* insertionAVL(Arbre* a, char * cle, int* h, Arbre** recup);


void ajouterVictime( Vehicule* v, int age, int type, int genre, int gravite);
Vehicule* ajouterVehicule(Arbre* a, int id, int trajet);
void crash_data(FILE * fichier);

