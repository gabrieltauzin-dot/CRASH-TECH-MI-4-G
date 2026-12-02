typedef struct {
	int nb_accident; 
	int indemne;
	int mort;
	int blesse_grave;
	int blesse_leger;
}Annee;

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
	

	
}StatAge;

typedef struct{
	int annee;
	int type;
	int genre;
	int naissance;
}Donnee;

typedef struct chainon{
	StatAge elmt;
	struct chainon* suivant;
}Chainon;

typedef struct liste{
	Chainon val;
	struct liste* suivant;
}Liste;

typedef struct arbre{
	Liste noeud;
	int eq;
	struct arbre* fg;
	struct arbre* fd;
}Arbre;
