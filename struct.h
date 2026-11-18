#include<stdio.h>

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
