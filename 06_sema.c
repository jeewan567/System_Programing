#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/msg.h>
#include<sys/sem.h>
#include<sys/ipc.h>
#include<sys/types.h>
union semun
 {
   	int val;
 	struct semid_ds *buf;
 	unsigned short  *array;
 	struct seminfo  *_buf;
 };

int main()
{
	#ifdef DEBUG
		printf("%s Begin\n",__FILE__);
	#endif
	union semun semob[4];
	int i;
	key_t key;
	int semId;
	key=ftok("shmc",777);
	semId=semget(key,4,IPC_CREAT|0666);
	if(semId < 0)
	{
		perror("semget");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s semaphore is created\n",__FILE__);
	//	system("ipcs");
	#endif
	for(i=0;i<4;i++)
	{
		if(semctl(semId,i,SETVAL,semob[i])==-1)
		{
			perror("semctl");
			exit(EXIT_FAILURE);
		}
		semob[i].val=1;
	}
	
	#ifdef DEBUG
		printf("%s End\n",__FILE__);
	#endif
	return 0;
}
