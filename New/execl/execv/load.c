#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main(int argc, char *argv[])
{
	printf("%s Program Begin\n",__FILE__);
	printf("argc:%d\n",argc);
	printf("argv:%s\n",argv[0]);
	printf("argv:%s\n",argv[1]);
	printf("argv:%s\n",argv[2]);
	int a=10;
	int b=20;
	int sum = a+b;
	printf("sum:%d\n",sum);
	return 0;
}
	

