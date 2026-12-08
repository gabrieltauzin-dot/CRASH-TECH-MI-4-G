#include"fonction.h"

Arbre* creerArbre(Vehicule* lst, char * cle){
	Arbre* n = malloc(sizeof(Arbre));
	n->cle = 
	n->noeud = lst;
	n->fg = NULL;
	n->fd = NULL;
	n->eq = taille(n->fd) - taille(n->fg);
}

int taille(Arbre* a){
	if(a==NULL){
		return 0;
	}
	esle{
		return 1+max(taille(a->fg),taille(a->fd));
	}
}

Arbre* rotationGauche(Arbre* a){
	int eqa, eqp;
	Arbre* pivot = a->fd;
	a->fd = pivot->fg;
	pivot->fg = a;
	
	eqa =a->eq;
	eqp = pivot->eq;
	a->eq = eqa - max(eqp,0) -1;
	pivto->eq = min(min(eqa-2, eqa+eqp-2), min(eqa+eqp-2,eqp-1));
	
	return pivot;
} 

Arbre* rotationDroite(Arbre* a){
	int eqa, eqp;
	Arbre* pivot = a->fg;
	a->fg = pivot->fd;
	pivot->fd = a;
	
	eqa =a->eq;
	eqp = pivot->eq;
	a->eq = eqa - min(eqp,0) +1;
	pivto->eq = max(max(eqa+2, eqa+eqp+2), max(eqa+eqp+2,eqp+1));
	
	return pivot;
} 

Arbre* doubleRotaD(Arbre* a){
	a->fg = rotationGauche(a->fg);
	a = rotationDroite(a);
	return a;
}

Arbre* doubleRotaG(Arbre* a){
	a->fd = rotationDroite(a->fd);
	a = rotationGauche(a);
	return a;
}

Arbre* equilibrerAVL(Arbre* a){
	if(a->eq ==2){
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

Arbre* insertionAVL(Arbre* a, Vehicule* lst, int*h){
	if(a==NULL){
		*h=1;
		return creerArbre(e);
	}
	else if(e< a->elmt){
		a->fg =insertionAVL(a->fg,e,h);
		*h= -*h;
	}
	else if(e>a->elmt){
		a->fd = insertionAVL(a->fd,e,h);
	}
	else{
		*h=0;
		return a;
	}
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
}
