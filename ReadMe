# Crash Tech

Programme en C qui calcule des statistiques sur les accidents de la route
en France entre 2005 et 2024, à partir d'un fichier CSV.

Fait par : Tauzin Gabriel, Dufour Raphaël, Badren Ziad
##-> Compilation
'''
make          # compile et crée l'exécutable crashTech
'''
'''
make clean    # supprime l'exécutable et les fichiers .o
'''

##-> Exécution
'''
./crashTech <MODE> <fichier.csv>
'''

Les deux arguments sont obligatoires.

  YEAR_DATA : Nombre d'accidents et de victimes par gravité pour une année 
  AGE_DATA : Pyramide des âges, avec filtres par genre et type d'usager 
  CRASH_DATA : Détail d'un accident (véhicules et victimes) recherché par année et ID 

  /!\ Le fichier csv doit être dans le dossier dans lequel ce programme est !

###--> Format du fichier CSV

Colonnes séparées par des `;`, avec une ligne d'en-tête :

year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose


