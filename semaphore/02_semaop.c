#ifndef __Headers
#define __Headers
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/sem.h>
#endif
union semun {
        int val;                        /* value for SETVAL */
        struct semid_ds *buf;    /* buffer for IPC_STAT & IPC_SET */
        unsigned short *array;   /* array for GETALL & SETALL */
};



int main()
{
	#ifdef DEBUG
		printf("%s Begin\n",__FILE__);
	#endif
	int semid;
	key_t key;
	key=ftok("id",555);
	semid=semget(key,4,0666|IPC_CREAT);
	if(semid < 0)
	{
		perror("semget");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s semafore is created\n",__FILE__);
	#endif
	union semun un[4];
	for(int i = 0; i < 4; i++)
	{
		un[i].val=1;
		if(semctl(semid,i,SETVAL,un[i])==-1)
		{
			perror("semctl:SETVAL");
			exit(EXIT_FAILURE);
		}
	}
	struct sembuf sem;
	sem.sem_num=1;
	sem.sem_op=-1;
	sem.sem_flg=SEM_UNDO;
	if(semop(semid,&sem,1)==-1)
	{
		perror("semop");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s running in crictical region\n",__FILE__);
	#endif
	sleep(5);
	#ifdef DEBUG
		printf("%s crictical region is over\n",__FILE__);
	#endif
	sem.sem_num=1;
	sem.sem_op=1;
	sem.sem_flg=SEM_UNDO;
	if(semop(semid,&sem,1)==-1)
	{
		perror("semop");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s crictical signal is over \n",__FILE__);
	#endif
		
	#ifdef DEBUG
		printf("%s End\n",__FILE__);
	#endif
	return 0;

}
