#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main()
{
	printf("%s Program Begin\n",__FILE__);
	printf("going to load load program\n");
	int rd =6;
	char buf[4];
	sprintf(buf,"%d",rd);
	execl("./load","load",buf,NULL);
	return 0;
}
	

