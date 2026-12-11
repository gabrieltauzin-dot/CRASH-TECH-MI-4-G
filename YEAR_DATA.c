#include"fonction.h"

Annee creeAnnee(){
	Annee a;
	a.nb_accident = 0;
	a.indemne = 0; 
	a.mort = 0;
	a.blesse_grave = 0;
	a.blesse_leger = 0;
	return a;
}


void year_data(FILE *fichier, Annee tab[TAILLE]){
	char tmp[1000];
	fgets(tmp,999,fichier);
	int b, an, id, severite;
	int r;
	while((r=fscanf(fichier,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &an, &id, &b, &b, &b, &severite, &b, &b, &b))==9){
		
		if(an < 2005 || an > 2024){
			printf("Erreur : annee %d hors de la plage 2005-2024\n", an);
			exit(1);
		}
		switch(severite){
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
		tab[an-2005].nb_accident = max(id,tab[an-2005].nb_accident);
	}
	if(r != EOF){
		printf("Erreur : fichier mal forme (ligne illisible)\n");
		exit(1);
	}
	int res=1;
	do{
		do {
			printf("Quel année voulez voir entre 2005 et 2024 ? (0 pour quitter)\n");
			scanf("%d",&res);
			videBuffer();
			if (res==0){
				return;
			}
		}while (res<2005 || res>2024);
		int i = res-2005;
		printf("Année : %d ,Nombre d'accident : %d, nombre de personne indemne : %d, nombre de mort : %d, nombre de blessé grave: %d, nombre de blessé légers : %d \n",i+2005,tab[i].nb_accident,tab[i].indemne,tab[i].mort,tab[i].blesse_grave,tab[i].blesse_leger);
		
	}while(res!=0);
}
