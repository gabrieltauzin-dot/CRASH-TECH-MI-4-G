
#include"fonction.h"

Victime* creeDonnee(){
	int vide;
	
	fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &qq.annee, &vide, &vide, &vide,&qq.type, &vide, &qq.genre, &qq.naissance, &vide)==9)
}

Victime* ajouterVictime(Donnee d; Victime* lst){
	//on cree une liste de victime, chaque chainon contient des donnée. 
	Victime* nouveau = malloc(sizeof(Victime));
	nouveau->elmt = d;
	nouveau->suivant = lst;
	return nouveau;
}

Vehicule* ajouterVehicule(Victime* v; Vehicule* lst){
	//on crée une liste de véhicule dans laquelle il y a une liste de victime
	Vehicule* nouveau = malloc(sizeof(Vehicule));
	nouveau->personne = v;
	nouveau->suivant  = lst;
}

Arbre* ajouterAVL(Vehicule* ajout, Arbres* a){
	//on cree un AVL avec dedans une liste de véhicule -> dans laquel il y a une liste de victime
	
}

void crash_data(){
	char tmp[1000];
	fgets(tmp,999,fichier);
	int vide;
	Donnee qq;
	Chainon* liste = NULL;
	
	while(fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &qq.annee, &vide, &vide, &vide,&qq.type, &vide, &qq.genre, &qq.naissance, &vide)==9){
		
	}

}
