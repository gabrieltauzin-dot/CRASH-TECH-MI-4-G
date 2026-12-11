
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
	Vehicule* prec = NULL;
	Vehicule* v = a->vehicules;
	while(v != NULL && v->id < id){
		prec = v;
		v = v->suivant;
	}
	while(v !=NULL && v->id ==id){
		if(v->id ==id){
				if (v->purpose<=0 && trajet>0){
						v->purpose = trajet;
				}
				return v;
		}
		v = v->suivant;
	}
	Vehicule* n = malloc(sizeof(Vehicule));
	if(n==NULL){
		printf("Erreur de mémoire\n");
		exit(1);
	}
	if(n == NULL){exit(1);}
	n->id = id;
	n->purpose = trajet;
	n->victimes = NULL;
	n->suivant = v;
	if(prec == NULL){
		a->vehicules = n;      
	}
	else{
		prec->suivant = n;
	}
	return n;
}
Arbre* rechercher(Arbre* a, char * elmt){
	if (a==NULL){
		return NULL;
	}
	else if (strcmp(elmt, a->cle)==0){
		return a;
	}
	else if (strcmp(elmt, a->cle)<0){
		return rechercher(a->fg,elmt);
	}
	else if (strcmp(elmt, a->cle)>0){
		return rechercher(a->fd,elmt);
	}
}


char* texteTrajet(int purpose){
	switch(purpose){
		case 1:  return "Domicile - travail";
		case 2:  return "Domicile - ecole";
		case 3:  return "Courses";
		case 4:  return "Deplacement professionnel";
		case 5:  return "Loisirs";
		case -1:
		case 0:  return "Non renseigne";
		default: return "Autre";          
	}
}


char* texteGenre(int genre){
	switch(genre){
		case 1:  return "Masculin";
		case 2:  return "Feminin";
		default: return "Non releve";
	}
}


char* texteGravite(int gravite){
	switch(gravite){
		case 1:  return "Indemne";
		case 2:  return "Tue";
		case 3:  return "Blesse grave";
		case 4:  return "Blesse leger";
		default: return "Inconnue";
	}
}


char* texteType(int type){
	switch(type){
		case 1:  return "Conducteur";
		case 2:  return "Passager";
		case 3:  return "Pieton";
		default: return "Inconnu";
	}
}


void afficherAccident(Arbre* accident){
	Vehicule* v = accident->vehicules;
	while(v != NULL){
		printf("Vehicule n°%d - Trajet : %s\n", v->id, texteTrajet(v->purpose));

		Victime* vic = v->victimes;
		while(vic != NULL){
			printf("   %s  ", texteType(vic->type));
			if(vic->age < 0){
				printf("age inconnu  ");
			}
			else{
				printf("%d ans  ", vic->age);
			}
			printf("%s  %s\n", texteGenre(vic->genre), texteGravite(vic->gravite));
			vic = vic->suivant;
		}
		printf("\n");
		v = v->suivant;
	}
}

void crash_data(FILE * fichier){
	char tmp[1000];
	fgets(tmp,999,fichier);
	int vide;
	int annee, naissance, type, genre, gravite, trajet, idv, idc;
	int h;
	Arbre * a = NULL;
	Arbre * recup = NULL;
	int r;
	while((r=fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &idc, &idv, &vide,&type, &gravite,&genre , &naissance, &trajet))==9){
		char cle[13];
		snprintf(cle, sizeof(cle), "%d%d", annee, idc);
		a = insertionAVL(a, cle, &h, &recup);
		Vehicule* v = ajouterVehicule(recup, idv, trajet);
		int age = -1;
		if (naissance>0){	
			age = annee-naissance;
		}
		ajouterVictime(v,age,type,genre,gravite);
	}
	if(r != EOF){
		printf("Erreur : fichier mal forme (ligne illisible)\n");
		exit(1);
	}
	int an=-1;
	int id=-1;
	do{
		printf("Saisissez l'annee \n");
		scanf("%d",&an);
		videBuffer();
		printf("Saisissez l'id de l'accident\n");
		scanf("%d",&id);
		videBuffer();
	}while (an<2005 || an>2024 && id<0);
	
	char recherche[13];
	snprintf(recherche,sizeof(recherche), "%d%d",an,id);
	Arbre* accident = rechercher(a, recherche);
	if (accident==NULL){
		printf("L'accident n'existe pas\n");
		return;
	}
	/*double nb;
	while(accident->vehicules !=NULL){
		printf("ID du vehicules : %d\nType de trajet : %d\n",accident->vehicules->id, accident->vehicules->purpose);
		while(accident->vehicules->victimes!=NULL){
			printf("AGE : %d   GENRE : %d   SEVERITE : %d\n",accident->vehicules->victimes->age, accident->vehicules->victimes->genre,accident->vehicules->victimes->gravite);
			accident->vehicules->victimes = accident->vehicules->victimes->suivant;
		}
		accident->vehicules = accident->vehicules->suivant;
		printf("\n\n");
		//nb++;*/
		afficherAccident(accident);
	
	//printf("%.0f",nb);

}
