#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<unistd.h>


int main()
{
	printf("%s Program Begin\n",__FILE__);
	int rd=fork();
	int n;
	switch(rd)
	{
		case 0: 
			sleep(4);
			printf("child is running:%d\n",rd);
			exit(n);
			break;

		case -1:
			printf("Error from fork\n");
			break;
		default:
			printf("parent is running:%d\n",rd);
			break;
	}
	wait(&n);
	printf("both are running\n");
	return 0;
}
