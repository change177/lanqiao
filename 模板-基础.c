#include <stdio.h>
#include <stdlib.h>
int main(void){
	int cnt=0,i;
	for(i=1;i<=2020;i++){
		if (i % 10 == 2)        cnt++;
		if (i / 10 % 10 == 2)   cnt++;
		if (i / 100 % 10 == 2)  cnt++;
		if (i / 1000 % 10 == 2) cnt++;
	}
	printf("%d",cnt);
	return 0;
} 

