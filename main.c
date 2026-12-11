#include"fonction.h"

int main(int argc, char** argv){
	if (argc !=3){
			printf("Erreur de saisie : il faut que l'appel du programme sois de la forme ./crashTech <MODE> <fichier.csv>\n");
			exit(1);
	}
	FILE * fichier = fopen(argv[2],"r"); //ouverture du fichier
	if (fichier == NULL){
		printf("Erreur : fichier introuvable\n");
			exit(1);
	}

	//Year_data
	if (!strcmp(argv[1],"YEAR_DATA")){
		
		Annee tab[TAILLE];
		for (int i=0;i<TAILLE;i++){
			tab[i]=creeAnnee();
		}
		year_data(fichier,tab);
	}

	//Age_data
	else if(!strcmp(argv[1],"AGE_DATA")){
		AGE_DATA(fichier);
	}

	//Crash_data
	else if(!strcmp(argv[1], "CRASH_DATA")){
		crash_data(fichier);
	}

	else {
		printf("Vous n'avez pas entrer de mode de tri");
	}
	fclose(fichier);
	return 0;
}
