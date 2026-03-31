#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main()
{
	printf("%s Program Begin\n",__FILE__);
	printf("going to load load program\n");
	char *buf[4]={
			"apple" ,"bnn", "cnn",NULL};
	execv("./load",buf);
	return 0;
}
	

