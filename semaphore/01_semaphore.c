#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/sem.h>
int main()
{
	#ifdef DEBUG
		printf("%s Begin\n",__FILE__);
	#endif
	int semid;
	key_t key;
	key=ftok("ftokf",33);
	semid=semget(key,3,IPC_CREAT);
	if(semid<0)
	{
		perror("semget");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s Semaphore Created\n",__FILE__);
		system("ipcs");
	#endif

	

	#ifdef DEBUG
		printf("%s End\n",__FILE__);
	#endif
	return 0;
}
	
