
#include"fonction.h"

void ajouterVictime( Vehicule* v, int age, int type, int genre, int gravite){
	Victime* n = malloc(sizeof(Victime));
	if ( n == NULL){exit(1);}
	n->age = age;
	n->type = type;
	n->genre = genre;
	n->gravite = gravite;
	n->suivant = v->victimes;
	v->victimes = n;
}

Vehicule* ajouterVehicule(Arbre* a, int id, int trajet){
	Vehicule* v = a->vehicules;
	while(v !=NULL){
		if(v->id >id){
				if (v->purpose<=0 && trajet>0){
						v->purpose = trajet;
				}
				return v;
		}
	v = v->suivant;
	}
	Vehicule* n = malloc(sizeof(Vehicule));
	if (n ==NULL){exit(1);}
	n->id = id;
	n->purpose = trajet;
	n->victimes = NULL;
	n->suivant = a->vehicules;
	a->vehicules = n;
	return n;
}

void crash_data(FILE * fichier){
	char tmp[1000];
	fgets(tmp,999,fichier);
	int vide;
	int annee, naissance, type, genre, gravite, trajet, idv, idc;
	int h;
	Arbre * a = NULL;
	Arbre * recup = NULL;
	int nb=0;
	while(fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &idc, &idv, &vide,&type, &gravite,&genre , &naissance, &trajet)==9){
		char cle[13];
		snprintf(cle, sizeof(cle), "%d%d", annee, idc);
		a = insertionAVL(a, cle,&h, &recup);
		Vehicule* v = ajouterVehicule(recup, idv, trajet);
		int age = -1;
		if (naissance>0){	
			age = annee-naissance;
		}
		ajouterVictime(v,age,type,genre,gravite);
		//nb++;
	}
	printf("%d",nb);
	printf("Lecture terminer");

}
