#include"header.h"
#include"declare.h"

int main()
{
#ifdef DEBUG
	printf("%s begin\n",__FILE__);
#endif
	int rd=semget((key_t)20,1,0666|IPC_CREAT);
	if(rd < 0)
	{
		perror("semget");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s Semaphore Created\n",__FILE__);
#endif
	arg test;
	test.val=2;
	if(semctl(rd,0,SETVAL,test)==-1)
	{
		perror("shmctl");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s Semaphore value initilized\n",__FILE__);
#endif
	
	if(semctl(rd,IPC_RMID,0)==-1)
	{
		perror("shmctl");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s Semaphore removed\n",__FILE__);
#endif
#ifdef DEBUG
	printf("%s end\n",__FILE__);
#endif
	return 0;
}

