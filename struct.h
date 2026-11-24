#include<stdio.h>
#define TAILLE 20




typedef struct {
	int nb_accident; 
	int indemne;
	int mort;
	int blesse_grave;
	int blesse_leger;
}Annee;

typedef struct {
	int age;
	int total;
	int pieton;
	int passager;
	int conducteur;
	int homme;
	int femme;
	int nonSpecifie
}StatAge;

typedef struct chainon{
	StatAge elmt;
	struct chainon* suivant;
}Chainon;

typedef struct c2c{
	Chainon lst;
	struct c2c* suivant;
}C2C;

typedef struct arbre{
	C2C noeud;
	struct arbre* fg;
	struct arbre* fd;
}Arbre;
