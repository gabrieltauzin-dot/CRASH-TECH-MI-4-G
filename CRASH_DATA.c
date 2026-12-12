
#include"fonction.h"

void ajouterVictime( Vehicule* v, int age, int type, int genre, int gravite){
	/*
	Procédure permettant d'ajouter une victime et toutes ses données à la liste de victimes contenues dans un Vehicule
	Arguments : une liste de chainon de type Vehicule, 4 int
	*/
	Victime* n = malloc(sizeof(Victime));  // Allocation d'espace pour la Victime
	if (n == NULL){
		exit(1);
	}
	n->age = age;
	n->type = type;
	n->genre = genre;
	n->gravite = gravite;
	n->suivant = v->victimes;  // Ajout au début de la liste
	v->victimes = n;
}

Vehicule* ajouterVehicule(Arbre* a, int id, int trajet){
	/*

	Argument : un Arbre*, 2 int
	Retourne : un pointeur vers un chainon Vehicule
	*/
	Vehicule* prec = NULL;  // On fait une variable pointant sur le véhicules précédent de la liste de véhicules, pour ensuite y ajouter le nouveau au bon endroit
	Vehicule* v = a->vehicules;
	while(v != NULL && v->id < id){  // On parcours la liste tant que l'id est plus petit que l'id en paramètre
		prec = v;
		v = v->suivant;
	}
	while(v !=NULL && v->id ==id){ // si l'id existe déja
		if(v->id ==id){
				if (v->purpose<=0 && trajet>0){ //si le purpose est pas renseignée et que on peut le mettre a jour, on le met a jours
						v->purpose = trajet;
				}
				return v;
		}
		v = v->suivant;
	}
	//sinon , on crée un véhicule car on l'as pas trouver puis on le relie au reste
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
	/*
	Fonction récursive permettant de rehercher un accident par sa clé dans un arbre
	Argument : un Arbre* et une chaine de caractères
	Retourne : un Arbre* (ou NULL si pas trouve)
	*/
	if (a==NULL){
		return NULL;
	}
	else if (strcmp(elmt, a->cle)==0){  // Noeud trouvé
		return a;
	}
	else if (strcmp(elmt, a->cle)<0){  // la clé recherché est plus petite que celle de cet arbre donc on cherche dans son fils gauche
		return rechercher(a->fg,elmt);
	}
	else{  // la clé recherché est plus grande que celle de cet arbre donc on cherche dans son fils droit
		return rechercher(a->fd,elmt);
	}
}


char* texteTrajet(int purpose){
	/*
	Fonction permettant de récupérer l'affichage correct du trajet
	Argument : un int
	Retourne : une chaine de caractères
	*/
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
	/*
	Fonction permettant de récupérer l'affichage correct concernant le genre de la personne
	Argument : un int
	Retourne : une chaine de caractères
	*/
	switch(genre){
		case 1:  return "Masculin";
		case 2:  return "Feminin";
		default: return "Non releve";
	}
}


char* texteGravite(int gravite){
	/*
	Fonction permettant de récupérer l'affichage correct concernant la gravité de la blessure
	Argument : un int
	Retourne : une chaine de caractères
	*/
	switch(gravite){
		case 1:  return "Indemne";
		case 2:  return "Tue";
		case 3:  return "Blesse grave";
		case 4:  return "Blesse leger";
		default: return "Inconnue";
	}
}


char* texteType(int type){
	/*
	Fonction permettant de récupérer l'affichage correct du type de personne (conducteur, passager, ou pieton)
	Argument : un int
	Retourne : une chaine de caractères
	*/
	switch(type){
		case 1:  return "Conducteur";
		case 2:  return "Passager";
		case 3:  return "Pieton";
		default: return "Inconnu";
	}
}


void afficherAccident(Arbre* accident){
	/*
	Procédure affichant la liste des victimes contenues dans Vehicule, ainsi que leurs caractéristiques
	Argument : un Arbre*
	*/
	Vehicule* v = accident->vehicules;
	while(v != NULL){
		printf("Vehicule n°%d - Trajet : %s\n", v->id, texteTrajet(v->purpose));

		Victime* vic = v->victimes;
		while(vic != NULL){  // Parcours de la liste des victimes, et affichage de leurs caractéristiques
			printf("   %s  ", texteType(vic->type));
			if(vic->age < 0){  // Si la donnée du fichier n'est pas renseignée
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

void libererVictimes(Victime* v){
	/*
	Procédure permettant de libérer les chainons de la liste de chainons Victimes
	Argument : une liste de chainons
	*/
	while(v != NULL){  // Parcourt de la liste de chainons
		Victime* suivant = v->suivant;   
		free(v);  // Libère le chainon
		v = suivant;
	}
}

void libererVehicules(Vehicule* v){
	/*
	Procédure permettant de libérer les chainons de la liste de chainons Vehicules, et la liste Victimes contenue dans Vehicule
	Argument : une liste de chainons
	*/
	while(v != NULL){  // Parcourt de la liste de chainons
		Vehicule* suivant = v->suivant;
		libererVictimes(v->victimes); // Libère les chainons de la liste Victimes contenue dans Vehicule
		free(v);  // Libère le chainon
		v = suivant;
	}
}

void libererArbre(Arbre* a){
	/*
	Procédure récursive permettant de libérer les noeuds d'un arbre, ainsi que les listes de chainons contenues dedans
	argument : un Arbre*
	*/
	if(a == NULL){
		return;
	}
	libererArbre(a->fg);  // Appel récursive avec le fils gauche
	libererArbre(a->fd);  // Appel récursive avec le fils droit
	libererVehicules(a->vehicules); 
	free(a);  // Libère l'arbre     
}

void crash_data(FILE * fichier){
	/*
	Procédure permettant de récupérer les données du fichier et de les trier par accident (dans des arbres) puis vehicules (dans des chainons) et par victimes (dans des chainons de chainons)
	Puis demande a l'utilisateur un accident a afficher, et en affiche ses données
	Argument : un FILE
	*/
	char tmp[1000];
	fgets(tmp,999,fichier);  // On passe la première ligne du fichier car c'est juste le nom des données
	int vide;
	int annee, naissance, type, genre, gravite, trajet, idv, idc;
	int h;
	Arbre * a = NULL;
	Arbre * recup = NULL;
	int r;
	while((r=fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &idc, &idv, &vide,&type, &gravite,&genre , &naissance, &trajet))==9){  // Lecture du fichier ligne par ligne
		char cle[13];
		snprintf(cle, sizeof(cle), "%d%d", annee, idc);  // Fusionne l'année et l'ID pour obtenir la clé du noeud de l'arbre
		a = insertionAVL(a, cle, &h, &recup); 
		Vehicule* v = ajouterVehicule(recup, idv, trajet);  // Ajout du véhicule au bon noeud de l'arbre
		int age = -1;
		if (naissance>0){
			age = annee-naissance;
		}
		ajouterVictime(v,age,type,genre,gravite);  // Ajout d'une victime dans le bon Vehicule
	}
	if(r != EOF){
		printf("Erreur : fichier mal forme (ligne illisible)\n");
		exit(1);
	}
	int an=-1;
	int id=-1;
	do{  // Boucle de vérification des scanf()
		printf("Saisissez l'annee \n");
		scanf("%d",&an);
		videBuffer();
		printf("Saisissez l'id de l'accident\n");
		scanf("%d",&id);
		videBuffer();
	}while (an<2005 || an>2024 || id<0);
	
	char recherche[13];
	snprintf(recherche,sizeof(recherche), "%d%d",an,id);  // Fusionne l'année et l'ID recherché pour obtenir la clé de l'accident voulu par l'utilisateur
	Arbre* accident = rechercher(a, recherche);
	if (accident==NULL){
		printf("L'accident n'existe pas\n");
		libererArbre(a);
		return;
	}
	afficherAccident(accident);
	libererArbre(a);
	

}
