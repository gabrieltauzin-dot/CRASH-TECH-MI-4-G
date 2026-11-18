#include<stdio.h>

typedef struct chainon{
char* val;
struct chainon* suivant;
}Chainon;

typedef struct liste{
Chainon lst;
struct liiste* suivant;
}Liste;

typedef struct arbre{
Liste noeud;
struct arbre* fg;
struct arbre* fd;
}Arbre;
