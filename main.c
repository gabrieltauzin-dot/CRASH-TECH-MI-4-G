#include"fonction.h"


int main(int argc, char** argv){
	FILE * fichier = fopen(argv[2],"r");
	if (fichier == NULL){
		printf("ERREUR");
			exit(1);
	}
	if (!strcmp(argv[1],"YEAR_DATA")){
		
		Annee tab[TAILLE];
		for (int i=0;i<TAILLE;i++){
			tab[i]=creeAnnee();
		}
		year_data(fichier,tab);
	}
	else if(!strcmp(argv[1],"AGE_DATA")){
		AGE_DATA(fichier);
	}
	else if(!strcmp(argv[1], "CRASH_DATA")){
		crash_data(fichier);
	}

	else {
		printf("Vous n'avez pas entrer de mode de tri");
	}
	return 0;
}
