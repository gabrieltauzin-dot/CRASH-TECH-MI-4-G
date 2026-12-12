typedef struct {
	int nb_accident; 
	int indemne;
	int mort;
	int blesse_grave;
	int blesse_leger;
}Annee;  // Structure pour stocker les données par année

typedef struct a {
	int age;
	/*int total;
	pieton; [2]
	passager; [1]
	conducteur; [0]
	homme; [1]
	femme; [2]
	nonSpecifie; [0] */
	int stat[3][3];

}StatAge;  // Structure contenant les statistiques de toutes les personnes d'un même age

typedef struct{
	int annee;
	int type;
	int genre;
	int naissance;
	int severite;
}Donnee;  // Structure permettant de stocker les données d'une personne

typedef struct chainon{
	StatAge elmt;
	struct chainon* suivant;
}Chainon;  // Structure chainon contenant un StatAge et un pointeur vers le Chainon suivant

typedef struct victime{
	int age;
	int type, genre, gravite;
	struct victime* suivant;
}Victime;  // Structure chainon contenant les données d'une victime et un pointeur vers la victime suivante

typedef struct vehicule{
	Victime* victimes;
	int id;
	int purpose;
	struct vehicule* suivant;
}Vehicule;  // Structure chainon contenant les données d'un trajet par véhicules avec une liste de chainon de ses victimes associés, et un pointeur vers le véhicule suivant

typedef struct arbre{
	Vehicule* vehicules;
	char cle[13];
	int eq;
	struct arbre* fg;
	struct arbre* fd;
}Arbre;  // Structure AVL dont chaque noeud représente un accident dans lequel contient un ID permettant de l'identifier, et une liste de chainons des véhicules associés
