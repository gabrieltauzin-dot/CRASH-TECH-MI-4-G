all : exe



main.o : main.c fonction.h structure.h
	gcc -o main.o -c main.c
	
AGE_DATA.o : AGE_DATA.c fonction.h structure.h
	gcc -o AGE_DATA.o -c AGE_DATA.c

YEAR_DATA.o : YEAR_DATA.c fonction.h structure.h
	gcc -o YEAR_DATA.o -c YEAR_DATA.c

exe : fonction_general.o YEAR_DATA.o AGE_DATA.o  main.o
	gcc *.o -o exe
	
fonction_general.o : fonction_general.c fonction.h structure.h 
	gcc -o fonction_general.o -c fonction_general.c
	
clean  :
	rm exe
	rm *.o
	
