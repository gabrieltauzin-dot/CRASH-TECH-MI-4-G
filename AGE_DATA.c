#include"fonction.h"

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
	for (int i=0; i<3;i++){
		for (int j=0;j<3;j++){
			nouveau.stat[i][j]=0;
		}
	}
	
	return nouveau;
}

Chainon* ajouterCTrier(Chainon* lstSA, StatAge sa){
	Chainon* n = creeChainon(sa);
	if(lstSA == NULL || lstSA->elmt.age > n->elmt.age){
		n->suivant = lstSA;
		return n;                
	}
	Chainon* lst = lstSA;
	while(lst->suivant != NULL && lst->suivant->elmt.age < n->elmt.age){
		lst = lst->suivant;
	}
	n->suivant = lst->suivant;
	lst->suivant = n;
	return lstSA;                 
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
    if (d.genre < 0 || d.genre > 2 ||
        d.type < 1 || d.type > 3) {
        return a;
    }

    a.stat[d.genre][d.type - 1]++;

    return a;
}

void libererChainons(Chainon* lst){
	while(lst != NULL){
		Chainon* suivant = lst->suivant;
		free(lst);
		lst = suivant;
	}
}

void pyramide(Chainon* lst){
	int tranche = 0;
	do{
		printf("quelle trange d'age ? \n");
		scanf("%d", &tranche);
		videBuffer();
	}while(tranche > 150 || tranche < 1);
	int genre=-1;
	do{
		printf("Voulez vous filtrez par genre ? \n[1] : Par homme\n[2] : Par femme \n[0] : Pas de filtre \n");
		scanf("%d", &genre);
		videBuffer();
	}while(genre > 2 || genre < 0);
	
	int type=-1;
	do{
		printf("Voulez vous filtrez par type ? \n[1] : Par conducteur \n[2] : Par passager  \n[3] : Par pieton \n[0] : Pas de filtre \n");
		scanf("%d", &type);
		videBuffer();
	}while(type > 3 || type < 0);
	
	long total = 0;                    // <-- à ajouter ici
	for(Chainon* p = lst; p != NULL; p = p->suivant){
		for(int i = 0; i < 3; i++){
			for(int j = 0; j < 3; j++){
				total += p->elmt.stat[i][j];
			}
		}
	}
	
	Chainon* plst = lst;
	
	while(plst != NULL){
		StatAge sa = creeSA(tranche);
		int debut = (plst->elmt.age / tranche) * tranche;
		int fin = debut+tranche-1;
		while(plst !=NULL && plst->elmt.age<= fin){
			if(plst != NULL){
				for(int i = 0; i<3;i++){
					for(int j=0;j<3;j++){
						sa.stat[i][j] += plst->elmt.stat[i][j];
					}
				}
				
				plst = plst->suivant;
				
			}
		}
		int tt=0;
		
		for(int i = 0;i<3;i++){
			for(int j=0;j<3;j++){
				tt+=sa.stat[i][j];
			}
		}
			
		if (tt!=0){
			printf("Tranche d'âge : %d-%d :\nNombre au total de personne  : %d\n",debut, fin, tt);
			switch (genre){
				case 1 :
					//homme
					switch (type){
						case 1 :
							//conducteur
							printf("pourcentage d'hommes conducteurs : %f%\n", ((float)sa.stat[genre][type - 1] / tt) * 100);
							break;
							
						case 2 :
							//passager
							printf("pourcentage d'hommes passagers : %f%\n", ((float)sa.stat[genre][type - 1] / tt) * 100);
							break;
							
						case 3 :
							//pieton
							printf("pourcentage d'hommes piétons : %f%\n", ((float)sa.stat[genre][type - 1] / tt) * 100);
							break;
							
						case 0 :
							//pas de filtre
							printf("pourcentage d'hommes : %f%\n", ((float)(sa.stat[genre][0]+sa.stat[genre][1]+sa.stat[genre][2]) / tt) * 100);
							break;
							
						default:
							printf("autre pb 1\n");
							break;
					}
					break;
					
				case 2 :
					//femme
					switch (type){
						case 1 :
							//conducteur
							printf("pourcentage de femmes conductrices : %f%\n", ((float)sa.stat[genre][type - 1] / tt) * 100);
							break;
							
						case 2 :
							//passager
							printf("pourcentage de femmes passagères : %f%\n", ((float)sa.stat[genre][type - 1] / tt) * 100);
							break;
							
						case 3 :
							//pieton
							printf("pourcentage de femmes piétonnes : %f%\n", ((float)sa.stat[genre][type - 1] / tt) * 100);
							break;
							
						case 0 :
							//pas de filtre
							printf("pourcentage de femmes: %f%\n", ((float)(sa.stat[genre][0]+sa.stat[genre][1]+sa.stat[genre][2]) / tt) * 100);
							break;
							
						default:
							printf("autre pb 2\n");
							break;
					}
					break;	
					
				case 0 :
					//pas de filtre
					switch (type){
						case 1 :
							//conducteur
							printf("pourcentage de conducteurs : %f%\n", ((float)(sa.stat[0][0]+sa.stat[1][0]+sa.stat[2][0]) / tt) * 100);
							break;
							
						case 2 :
							//passager
							printf("pourcentage de passagers : %f%\n", ((float)(sa.stat[0][1]+sa.stat[1][1]+sa.stat[2][1]) / tt) * 100);
							break;
							
						case 3 :
							//pieton
							printf("pourcentage de piétons : %f%\n", ((float)(sa.stat[0][2]+sa.stat[1][2]+sa.stat[2][2]) / tt) * 100);
							break;
							
						case 0 :
							//pas de filtre
							printf("Nombre total : %.3f%%\n", tt*100.0 / total);
							break;
							
						default:
							printf("autre pb 3\n");
							break;
					}
					break;
				default :
					printf("problème ici\n");
					break;
			}
			printf("\n\n");
			
		}
	}
}


void AGE_DATA(FILE *fichier){
	
	char tmp[1000];
	fgets(tmp,999,fichier);
	int vide;
	Donnee qq;
	Chainon* liste = NULL;
	int r;
	while((r=fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &qq.annee, &vide, &vide, &vide,&qq.type, &vide, &qq.genre, &qq.naissance, &vide))==9){
		int age = qq.annee - qq.naissance;
		Chainon* stocke = trouverC(liste,age);
		if(qq.naissance > 0 && age >= 0){
			if (stocke==NULL ){
				liste = ajouterCTrier(liste,creeSA(age));
				stocke = trouverC(liste,age);
				
			}
			stocke->elmt=incremente(qq,stocke->elmt);
		}
	
	}
	if(r != EOF){
		printf("Erreur : fichier mal forme (ligne illisible)\n");
		exit(1);
	}
	
	pyramide(liste);
	libererChainons(liste);
}






