#include"structure.h"
#include"fonction.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
Chainon* creeChainon(StatAge a){
	Chainon* nouveau = malloc(sizeof(Chainon));
	if (nouveau==NULL){
		printf("ERREUR DE MEMOIRE !\n");
		exit(1);
	}
	nouveau->elmt = a;
	nouveau->suivant = NULL;
	return nouveau;
}
StatAge creeSA(int age){
	StatAge nouveau;
	nouveau.age = age;
	nouveau.total=0;
	nouveau.pieton=0;
	nouveau.passager=0;
	nouveau.conducteur=0;
	nouveau.homme=0;
	nouveau.femme=0;
	nouveau.nonSpecifie=0;
	
	return nouveau;
}

Chainon* ajouterCTrier(Chainon* lstSA, StatAge sa){
	Chainon* n=creeChainon(sa);
	Chainon* lst = lstSA;
	if (lstSA == NULL){
		lst = n;
	}
	else if (lst->elmt.age>n->elmt.age){
		n->suivant = lst;
		lst = n;
	}
	else{
		while(lst->suivant !=NULL && lst->suivant->elmt.age<n->elmt.age){
			lst = lst->suivant;
			}
		if (lst->suivant ==NULL){
			lst->suivant = n;
		}
		else{
			n->suivant = lst->suivant;
			lst->suivant = n;
		}
	}
	return lst;
}

Chainon* trouverC(Chainon* lst, int age){
	while(lst!=NULL){
		if(lst->elmt.age == age){
			return lst;
		}
		lst = lst->suivant;
	}
	return NULL;
}

StatAge incremente(Donnee d, StatAge a){
	//printf("JE BZ VOS MERE LES PUTES");
	a.total+=1;
	switch(d.type){
		case 1 : 
			a.conducteur++;
			break;
		case 2 : 
			a.passager++;
			break;
		case 3 : 
			a.pieton++;
			break;
		default :
			break;
	}
	switch(d.genre){
		case 1 : 
			a.homme++;
			break;
		case 2 :
			a.femme++;
			break;
		default :
			a.nonSpecifie++;
			break;
	}
	return a;
	
}

void affiche (Chainon* lst){
	while(lst !=NULL){
		printf("Age : %d,Nombre au total : %d, nombre de conducteur : %d, nombre passager : %d, nombre pieton : %d, nombre d'homme : %d, nombre de femme : %d, nombre de non spécifié : %d\n",lst->elmt.age,lst->elmt.total,lst->elmt.conducteur,lst->elmt.passager,lst->elmt.pieton,lst->elmt.homme,lst->elmt.femme,lst->elmt.nonSpecifie);
		lst = lst->suivant;
	}
	printf("\n");
} 

void pyramide(Chainon* lst){
	int tranche = 0;
	do{
		printf("quelle trange d'age ? \n");
		scanf("%d", &tranche);
		videBuffer();
	}while(tranche > 150 || tranche < 1);
	Chainon* plst = lst;
	while(plst != NULL){
		StatAge sa = creeSA(tranche);
		for(int i = 0; i < tranche && plst!=NULL; i++){
			if(plst != NULL){
				sa.total += plst->elmt.total;
				sa.pieton += plst->elmt.pieton;
				sa.passager += plst->elmt.passager;
				sa.conducteur += plst->elmt.conducteur;
				sa.homme += plst->elmt.homme;
				sa.femme += plst->elmt.femme;
				sa.nonSpecifie += plst->elmt.nonSpecifie;
				plst = plst->suivant;
			}
		}
		printf("%d\n",sa.pieton);
		printf("%f\n",(float)sa.pieton/sa.total);
		printf("Tranche d'âge : %d-%d,Nombre au total : %d, pourcentage conducteur : %f%, pourcentage passager : %f%, pourcentage pieton : %f%, pourcentage d'homme : %f%, pourcentage de femme : %f%, pourcentage de non spécifié : %f%\n",plst->elmt.age-tranche, plst->elmt.age, sa.total, ((float)sa.conducteur / sa.total) * 100, ((float)sa.passager / sa.total) * 100, ((float)sa.pieton / sa.total) * 100, ((float)sa.homme / sa.total) * 100, ((float)sa.femme / sa.total) * 100, ((float)sa.nonSpecifie / sa.total) * 100);
	}
}

void AGE_DATA(FILE *fichier){
	
	char tmp[1000];
	fgets(tmp,999,fichier);
	int vide;
	Donnee qq;
	Chainon* liste = NULL;
	
	while(fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &qq.annee, &vide, &vide, &vide,&qq.type, &vide, &qq.genre, &qq.naissance, &vide)==9){
		
		int age = qq.annee - qq.naissance;
		Chainon* stocke = trouverC(liste,age);
		if(qq.naissance!=0){
			if (stocke==NULL ){
				liste = ajouterCTrier(liste,creeSA(age));
				stocke = trouverC(liste,age);
				
			}
			stocke->elmt=incremente(qq,stocke->elmt);
		}
	
	}
	affiche(liste);
	//pyramide(liste);
}

int main(){
	FILE * f= fopen("cy_crash_tech_big_shuffled.csv","r");
	if (f==NULL){
			printf("ERREUR");
			exit(1);
		}
	AGE_DATA(f);
	
}






