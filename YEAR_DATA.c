#include"fonction.h"

Annee creeAnnee(){
	/*
	Fonction permettant de créer une variable année et initie toutes ses valeurs à 0
	Argument : aucun
	Retourne : une variable de type Annee
	*/
	Annee a;
	a.nb_accident = 0;
	a.indemne = 0; 
	a.mort = 0;
	a.blesse_grave = 0;
	a.blesse_leger = 0;
	return a;
}


void year_data(FILE *fichier, Annee tab[TAILLE]){
	/*
	Procédure récupérant les données d'un fichier csv, les trie par année dans un tableau, puis demande à l'utilisateur quel année afficher
	il affichera sur l'année concerné, le nombre d'accidents, de morts, de bléssés graves, de bléssés légers et de personnes indemnes
	Argument : un fichier contenant les données, et un tableau de taille constante TAILLE contenant des structure Annee
	*/
	char tmp[1000];
	fgets(tmp,999,fichier);  // On passe la premiere ligne du fichier car c'est celle avec le nom des colonnes
	int b, an, id, severite;  // b sert de variable temporaire pour récuperer les valeurs du fichier qui ne nous servent pas lors de la lecture d'une ligne
	int r;
	while((r=fscanf(fichier,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &an, &id, &b, &b, &b, &severite, &b, &b, &b))==9){  // On parcourt le fichier ligne par ligne
		
		if(an < 2005 || an > 2024){
			printf("Erreur : annee %d hors de la plage 2005-2024\n", an);
			exit(1);
		}
		switch(severite){  // On incrémente une des variables de la structure Annee en fonction de la victime étudié
			case 0: 
				break;
			case 1 : 
				tab[an-2005].indemne++;
				break;
			case 2: 
				tab[an-2005].mort++;
				break;
			case 3:
				tab[an-2005].blesse_grave++;
				break;
			case 4:
				tab[an-2005].blesse_leger++;
				break;
			default :
				printf("Errreur : gravité inconnue\n");
				exit(2);
		}
		tab[an-2005].nb_accident = max(id,tab[an-2005].nb_accident);  // L'ID le plus haut de victime sur une année c'est le nombre d'accident 
	}																  // donc à chaque victime on remet le total d'accident égal au max entre l'ID actuel, et l'ancien nombre d'accidents
	if(r != EOF){
		printf("Erreur : fichier mal forme (ligne illisible)\n");
		exit(1);
	}
	int res=1;
	do{	// Boucle pour permettre a l'utilisateur de demander, jusqu'à ce qu'il veuille arrêter, les informations recueillis sur une année
		do { // Boucle de vérification pour le scanf()
			printf("Quel année voulez voir entre 2005 et 2024 ? (0 pour quitter)\n");
			scanf("%d",&res);
			videBuffer();
			if (res==0){
				return;
			}
		}while (res<2005 || res>2024);
		int i = res-2005;  // On récupère la position de l'année voulu dans le tableau
		printf("Année : %d ,Nombre d'accident : %d, nombre de personne indemne : %d, nombre de mort : %d, nombre de blessé grave: %d, nombre de blessé légers : %d \n",i+2005,tab[i].nb_accident,tab[i].indemne,tab[i].mort,tab[i].blesse_grave,tab[i].blesse_leger);
		// Et on affiche les éléments de l'année voulue
	}while(res!=0);
}
