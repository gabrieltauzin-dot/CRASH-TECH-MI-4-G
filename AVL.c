#include"fonction.h"

Arbre* creerArbre( char * cle){
	Arbre* n = malloc(sizeof(Arbre));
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

Arbre* insertionAVL(Arbre* a, char * cle, int *h,Arbre** recup){
	if(a==NULL){
		*h=1;
		*recup= creerArbre(cle);
		return *recup ;
	}
	else if(strcmp(cle, a->cle)<0){
		a->fg =insertionAVL(a->fg,cle,h,recup);
		*h= -*h;
	}
	else if(strcmp(cle,a->cle)>0){
		a->fd = insertionAVL(a->fd,cle,h,recup);
	}
	else{
		*h=0;
		*recup = a;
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
