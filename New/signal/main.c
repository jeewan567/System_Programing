#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<signal.h>
void interupt(int rd)
{
	printf("Intreupt Recevied:%d\n",rd);
	
}
int main()
{
	printf("%s Program Begin\n",__FILE__);
	signal(2,interupt);
	while(1)
	{
		sleep(1);
		printf("hello\n");	
	}
	return 0;
}
	

