#include"fonction.h"

int max(int a, int b){
	return a>b ? a:b;
}

int min(int a, int b){
	return a>b ? b:a;
}

void videBuffer(){
	while(getchar()!='\n');
}
