#include"fonction.h"

Arbre* creerArbre( char * cle){
	/*
	Fonction permettant de créer le noeud d'un arbre avec un ID
	Argument : une liste de caractères
	Retourne : un Arbre*
	*/
	Arbre* n = malloc(sizeof(Arbre)); // Allocation d'espace pour l'arbre
	if(n==NULL){
		printf("ERREUR de mémoire\n");
		exit(1);
	}
	strcpy(n->cle,cle);
	n->vehicules = NULL;
	n->fg = NULL;
	n->fd = NULL;
	n->eq = 0;
	return n;
}


Arbre* rotationGauche(Arbre* a){
	/*
	Fonction effecuant la rotation gauche sur un AVL pour le rééquilibrer, met à jour l'équilibre des noeuds puis renvoie l'arbre équilibré
	Argument : un Arbre*
	Retourne : un Arbre*
	*/
	int eqa, eqp;
	Arbre* pivot = a->fd;
	a->fd = pivot->fg;
	pivot->fg = a;
	
	eqa =a->eq;
	eqp = pivot->eq;
	a->eq = eqa - max(eqp,0) -1;
	pivot->eq = min(min(eqa-2, eqa+eqp-2), min(eqa+eqp-2,eqp-1));
	
	return pivot;
} 

Arbre* rotationDroite(Arbre* a){
	/*
	Fonction effecuant la rotation droite sur un AVL pour le rééquilibrer, met à jour l'équilibre des noeuds puis renvoie l'arbre équilibré
	Argument : un Arbre*
	Retourne : un Arbre*
	*/
	int eqa, eqp;
	Arbre* pivot = a->fg;
	a->fg = pivot->fd;
	pivot->fd = a;
	
	eqa =a->eq;
	eqp = pivot->eq;
	a->eq = eqa - min(eqp,0) +1;
	pivot->eq = max(max(eqa+2, eqa+eqp+2), max(eqa+eqp+2,eqp+1));
	
	return pivot;
} 

Arbre* doubleRotaD(Arbre* a){
	/*
	Fonction effecuant la double rotation gauche sur un AVL pour le rééquilibrer, met à jour l'équilibre des noeuds puis renvoie l'arbre équilibré
	Argument : un Arbre*
	Retourne : un Arbre*
	*/
	a->fg = rotationGauche(a->fg);
	a = rotationDroite(a);
	return a;
}

Arbre* doubleRotaG(Arbre* a){
	/*
	Fonction effecuant la double rotation droite sur un AVL pour le rééquilibrer, met à jour l'équilibre des noeuds puis renvoie l'arbre équilibré
	Argument : un Arbre*
	Retourne : un Arbre*
	*/
	a->fd = rotationDroite(a->fd);
	a = rotationGauche(a);
	return a;
}

Arbre* equilibrerAVL(Arbre* a){
	/*
	Fonction permettant de rééquilibré un AVL selon l'équilibre actuel des noeuds
	Argument : un Arbre*
	Retourne : un Arbre*
	*/
	if(a->eq ==2){  // enchainement de if pour vérifier quel type de rotation utiliser
		if(a->fd->eq ==-1){
			return doubleRotaG(a);
		}
		else {
			return rotationGauche(a);
		}
		
	}
	else if (a->eq == -2){
		if(a->fg->eq==1){
			return doubleRotaD(a);
		}
		else{
			return rotationDroite(a);
		}
		
	}
	return a;
	 
}

Arbre* insertionAVL(Arbre* a, char * cle, int *h,Arbre** recup){
	/*
	Fonction récursive permettant de créer un arbre a partir d'un ID et de l'insérer dans un AVL tout en rééquilibrant celui-ci et en mettant a jour la valeur d'équilibre des noeuds
	Argument : un Arbre*, une liste de caractères, un int* et un pointeur vers un Arbre*
	Retourne : un Arbre*
	*/
	if(a==NULL){
		*h=1;  // h sert au rééquilibrage
		*recup= creerArbre(cle);
		return *recup ; // Si l'arbre est vide, c'est qu'on est au bon endroit donc on insère le nouvel arbre
	}
	else if(strcmp(cle, a->cle)<0){  // Compare les listes de caractères et si l'ID du nouvel arbre est plus petit
		a->fg =insertionAVL(a->fg,cle,h,recup);  // On rappelle la fonction avec le fils gauche
		*h= -*h;
	}
	else if(strcmp(cle,a->cle)>0){  // Compare les listes de caractères et si l'ID du nouvel arbre est plus grand
		a->fd = insertionAVL(a->fd,cle,h,recup);  // On rappelle la fonction avec le fils droit
	}
	else{  // Le noeud se trouvait déjà dans l'arbre
		*h=0;
		*recup = a;
		return a;
	}
	// rééquilibrage
	if (*h!=0){
		a->eq = a->eq+*h;
		a = equilibrerAVL(a);
		if (a->eq == 0){
			*h=0;
		}
		else{
			*h=1;
		}
	}
	return a;
}
