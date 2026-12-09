all : crashTech

main.o : main.c fonction.h structure.h
	gcc -o main.o -c main.c
	
AGE_DATA.o : AGE_DATA.c fonction.h structure.h
	gcc -o AGE_DATA.o -c AGE_DATA.c

YEAR_DATA.o : YEAR_DATA.c fonction.h structure.h
	gcc -o YEAR_DATA.o -c YEAR_DATA.c
	
fonction_general.o : fonction_general.c fonction.h structure.h 
	gcc -o fonction_general.o -c fonction_general.c
AVL.o : AVL.c fonction.h structure.h
	gcc -o AVL.o -c AVL.c

CRASH_DATA.o : CRASH_DATA.c fonction.h structure.h
	gcc -o CRASH_DATA.o -c CRASH_DATA.c

crashTech : fonction_general.o YEAR_DATA.o AGE_DATA.o  main.o CRASH_DATA.o AVL.o
	gcc *.o -o crashTech
	
clean  :
	rm crashTech
	rm *.o
	
