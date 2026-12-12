#include"fonction.h"

Chainon* creeChainon(StatAge a){
	/*
	Fonction permettant de créer un nouveau Chainon contenant un StatAge
	Argument : Une variable de type StatAge
	Retourne : Une variable de type Chainon
	*/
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
	/*
	Fonction permettant de créer un StatAge et d'initialiser toutes les cases du tableau qu'il contient a 0
	Argument : un int
	Retourne : Une variable de type StatAge
	*/
	StatAge nouveau;
	nouveau.age = age;
	for (int i=0; i<3;i++){  // Double boucle permettant d'initialiser chaque cases du tableau de tableau à 0
		for (int j=0;j<3;j++){
			nouveau.stat[i][j]=0;
		}
	}
	return nouveau;
}

Chainon* ajouterCTrier(Chainon* lstSA, StatAge sa){
	/*
	Fonction permettant d'ajouter à une liste de chainon, un chainon contenant un StatAge
	Arguments : une liste de Chainon et un StatAge
	Retourne : la liste de Chainon
	*/
	Chainon* n = creeChainon(sa);
	if(lstSA == NULL || lstSA->elmt.age > n->elmt.age){  // Si la liste est vide, ou que l'age du premier élément est plus grand que notre nouveau chainon
		n->suivant = lstSA;  // On ajoute notre nouveau chainon en début de liste
		return n;                
	}
	Chainon* lst = lstSA;
	while(lst->suivant != NULL && lst->suivant->elmt.age < n->elmt.age){  // Sinon on parcours la liste jusqu'a ce que le chainon suivant soit, soit nul, soit supérieur a notre nouveau chainon
		lst = lst->suivant;
	}
	n->suivant = lst->suivant;  // On ajoute le chainon à la liste
	lst->suivant = n;
	return lstSA;                 
}

Chainon* trouverC(Chainon* lst, int age){
	/*
	Fonction permettant de chercher dans une liste de chainon, un chainon contenant l'age
	puis renvoie un pointeur vers celui-ci si trouvé, sinon NULL
	Arguments : Une liste de Chainon et un int
	Retourne : une liste de Chainon (ou NULL si pas trouvé)
	*/
	while(lst!=NULL){   // On parcourt la liste pour trouver un certain age
		if(lst->elmt.age == age){ 
			return lst;  // Si trouvé, on renvoie un pointeur sur le chainon en question 
		}
		lst = lst->suivant;
	}
	return NULL;
}

StatAge incremente(Donnee d, StatAge a){
	/*
	Permet d'augmenter les valeurs contenue dans le StatAge en fonction d'un Donnee
	Arguments : Une Donnee et un StatAge
	Retourne : un StatAge
	*/
    if (d.genre < 0 || d.genre > 2 ||
        d.type < 1 || d.type > 3) {  // Si la valeur obtenue est erronée on renvoit juste a
        return a;
    }

    a.stat[d.genre][d.type - 1]++;  // Sinon on incrémente la case du tableau correspondante

    return a;
}

void libererChainons(Chainon* lst){
		/*
		procédure Libèrant les Chainons de la liste de Chainon
		Argument : Une liste de Chainon
		*/
	while(lst != NULL){
		Chainon* suivant = lst->suivant;  // On parcourt la liste de chainon
		free(lst);  // Et on libère chaque chainon
		lst = suivant;
	}
}

//void pyramide(Chainon* lst){
	/*
	Procédure permettant a l'utilisateur de choisir une taille de tranche d'age et des filtres, puis affiche les données par tranche d'age d'une liste de chainons
	Argument : Une liste de chainons
	*/
/*
	int tranche = 0;
	do{  // Boucle de vérification du scanf()
		printf("quelle trange d'age ? \n");
		scanf("%d", &tranche);
		videBuffer();
	}while(tranche > 150 || tranche < 1);
	int genre=-1;
	do{  // Boucle de vérification du scanf()
		printf("Voulez vous filtrez par genre ? \n[1] : Par homme\n[2] : Par femme \n[0] : Pas de filtre \n");
		scanf("%d", &genre);
		videBuffer();
	}while(genre > 2 || genre < 0);
	
	int type=-1;
	do{  // Boucle de vérification du scanf()
		printf("Voulez vous filtrez par type ? \n[1] : Par conducteur \n[2] : Par passager  \n[3] : Par pieton \n[0] : Pas de filtre \n");
		scanf("%d", &type);
		videBuffer();
	}while(type > 3 || type < 0);
	
	long total = 0;
	for(Chainon* p = lst; p != NULL; p = p->suivant){
		for(int i = 0; i < 3; i++){  
			for(int j = 0; j < 3; j++){
				total += p->elmt.stat[i][j];  // On additionne toutes les données pour avoir les statistiques totales
			}
		}
	}
	
	Chainon* plst = lst;
	
	while(plst != NULL){
		StatAge sa = creeSA(tranche);  // On va stocker les données de plusieurs années pour avoir les stats sur la tranche demandée
		int debut = (plst->elmt.age / tranche) * tranche;  // On récupère le début et la fin de la tranche en cours pour pouvoir afficher correctement celle-ci après
		int fin = debut+tranche-1;
		while(plst !=NULL && plst->elmt.age<= fin){
			if(plst != NULL){
				for(int i = 0; i<3;i++){
					for(int j=0;j<3;j++){
						sa.stat[i][j] += plst->elmt.stat[i][j];  // Addition des données de la tranche d'age
					}
				}
				
				plst = plst->suivant;
				
			}
		}
		int tt=0;
		
		for(int i = 0;i<3;i++){
			for(int j=0;j<3;j++){
				tt+=sa.stat[i][j];  // On récupère le total de personnes dans cette tranche d'age
			}
		}
			
		if (tt!=0){

			// Affichage, via plusieurs switch case, des statistiques en fonction des filttres demandés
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
}*/

void pyramide(Chainon* lst){
	/*
	Procédure permettant a l'utilisateur de choisir une taille de tranche d'age et des filtres, puis affiche les données par tranche d'age d'une liste de chainons
	Argument : Une liste de chainons
	*/
	if (lst==NULL){
		printf("Rien a afficher);
		return;
	}
	
	//pour gérer l'affichage après
	
	char* nomsGenre[] = {"Tous", "Hommes", "Femmes"};
	char* nomsType[] = {"Tous", "Conducteurs", "Passagers", "Piétons"};
	//demande des filtres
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

	//creation du nombre de tranche;
	Chainon* dernier = lst;
	
	while(dernier->suivant != NULL){//on cherche le dernier pour calculer le nombre de trnahce exact
		dernier = dernier->suivant;
	}
	int nb = dernier->elmt.age / tranche + 1;
	long valeurs[nb];
	for(int i = 0; i < nb; i++){
		valeurs[i] = 0;
	}
	
	Chainon* p = lst;
	//on additionne chaque age dans leur tranche
	while(p!=NULL){
		int i = p->elmt.age /tranche; //numero de la tranche
		for(int g = 0; g < 3; g++){//les genres
			if(genre == 0 || g == genre){ //si c'est sans filtre ou le genre qu'on renseigne
				for(int j = 0; j < 3; j++){//type
					if(type == 0 || j == type - 1){
						valeurs[i] += p->elmt.stat[g][j];//on ajoute le nombre de personne
					}
				}
			}
		}
		p = p->suivant;
	}
	//calcul pour l'affichage
	long total = 0;
	long maxi = 0; //pour les longueurs de barres
	int bas = -1; //num de la premiere tranche
	int haut = -1; //num de la dernière tranche
	for(int i = 0; i < nb; i++){
		total += valeurs[i];
		if(valeurs[i] > maxi){
			maxi = valeurs[i];
		}
		if(valeurs[i] > 0){
			if(bas < 0){ //on garde en mémoire la première tranche non vice
				bas = i;
			}
			haut = i; //on met à jour la dernière à chaque tranche non vide
		}
	}
	if(total == 0){//pour éviter la div par zero
		printf("\nAucune personne ne correspond à ces filtres.\n");
		return;
	}
	//affichage
	printf("\nFiltres appliqués\n");
	printf("  Tranches d'âge : %d ans\n", tranche);
	printf("  Genre          : %s\n", nomsGenre[genre]);
	printf("  Usagers        : %s\n", nomsType[type]);
	printf("  Personnes      : %ld\n\n", total);

	for(int i = haut; i >= bas; i--){
		int debut = i * tranche;
		int fin = debut + tranche - 1;

		// longueur de la barre : proportionnelle à la plus grande valeur 
		int n = (int)(valeurs[i] * 50 / (double)maxi + 0.5);
		if(valeurs[i] > 0 && n == 0){
			n = 1;//pour pas qu'une tranche ai pas de #
		}

		printf("%3d-%-3d ", debut, fin);//nom de la tranche
		for(int k = 0; k < n; k++){
			printf("#"); //affichage de la barre
		}
		printf(" %.1f%%\n", valeurs[i] * 100.0 / total);
	}
}

void AGE_DATA(FILE *fichier){
	/*
	Procédure stockant les données d'un fichier pour ensuite afficher les statistiques par age des personnes, l'utilisateur pourra décider d'une taille de tranche d'age pour afficher les données
	et de mettre ou non des filtres
	Argument : Un FILE
	*/
	char tmp[1000];
	fgets(tmp,999,fichier);  // On passe la première ligne du fichier car il y a juste le nom des différentes données
	int vide;  // Variable temporaire pour récupérer les données inutile
	Donnee qq;  // Variable pour stocker les données liés à une personne
	Chainon* liste = NULL; 
	int r;
	while((r=fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &qq.annee, &vide, &vide, &vide,&qq.type, &vide, &qq.genre, &qq.naissance, &vide))==9){  // On récupère les données qui nous intérresse par ligne
		int age = qq.annee - qq.naissance;
		Chainon* stocke = trouverC(liste,age);
		if(qq.naissance > 0 && age >= 0){  // On fait attention à ce que les données du fichier soit correcte
			if (stocke==NULL ){  // Si le chainon de l'age de la personne n'existe pas encore
				liste = ajouterCTrier(liste,creeSA(age));  // On le créé puis l'ajoute à la liste
				stocke = trouverC(liste,age);
				
			}
			stocke->elmt=incremente(qq,stocke->elmt);  // On ajoute les données de la personne
		}
	
	}
	if(r != EOF){
		printf("Erreur : fichier mal forme (ligne illisible)\n");
		exit(1);
	}
	
	pyramide(liste);
	libererChainons(liste);
}






