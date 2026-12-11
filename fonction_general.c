#include"fonction.h"

int max(int a, int b){
	/*
	Fonction qui renvoie l'entier le plus grand entre deux valeurs misent en arguments
	arguements : 2 int
	retourne : 1 int
	*/
	return a>b ? a:b;
}

int min(int a, int b){
	/*
	Fonction qui renvoie l'entier le plus petit entre deux valeurs misent en arguments
	arguements : 2 int
	retourne : 1 int
	*/
	return a>b ? b:a;
}

void videBuffer(){
	int c;
	while((c=getchar())!='\n' && c != EOF);
}
