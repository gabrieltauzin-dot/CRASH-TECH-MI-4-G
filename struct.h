#include<stdio.h>
#define TAILLE 20




typedef struct {
	int nb_accident; 
	int indemne;
	int mort;
	int blesse_grave;
	int blesse_leger;
}Annee;

typedef struct chainon{
char* val;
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
