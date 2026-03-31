#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/sem.h>
union semun {
        int val;                        /* value for SETVAL */
        struct semid_ds *buf;    /* buffer for IPC_STAT & IPC_SET */
        unsigned short *array;   /* array for GETALL & SETALL */
        struct seminfo  *__buf;   /* buffer for IPC_INFO */
};
/*
struct sembuf {
        unsigned short  sem_num;        
       short           sem_op;        
       short           sem_flg;      
};

*/

int main()
{
	#ifdef DEBUG
		printf("%s Begin\n",__FILE__);
	#endif
	key_t key;
	int semid;
	key=ftok("id",55);
	semid=semget(key,5,0666|IPC_CREAT);
	if(semid < 0 )
	{
		perror("semget");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s semaphore is created\n",__FILE__);
	#endif
	union semun un;
	un.val=3;
	if(semctl(semid,2,SETVAL,un)==-1)
	{
		perror("semctl:SETVAL");
		exit(EXIT_FAILURE);
	}

	struct sembuf sop;
	sop.sem_num=2;
	sop.sem_op=-1;
	//sop.sem_flg=0;
//	sop.sem_flg=IPC_NOWAIT;
	sop.sem_flg=SEM_UNDO;
	if(semop(semid,&sop,1)==-1)
	{
		perror("semop");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s Critical rigion is running\n",__FILE__);
	#endif
	sleep(5);
	#ifdef DEBUG
		printf("%s Critical rigion is over\n",__FILE__);
	#endif
	sop.sem_num=2;
	sop.sem_op=-1;
	sop.sem_flg=SEM_UNDO;
	//sop.sem_flg=0;
	//sop.sem_flg=IPC_NOWAIT;
	if(semop(semid,&sop,1)==-1)
	{
		perror("semop");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s Critical rigion is 2nd time running\n",__FILE__);
	#endif
	sleep(5);
	#ifdef DEBUG
		printf("%s Critical rigion is over\n",__FILE__);
	#endif
	sop.sem_num=2;
	sop.sem_op=-1;
	sop.sem_flg=SEM_UNDO;
	//sop.sem_flg=0;
	//sop.sem_flg=IPC_NOWAIT;
	if(semop(semid,&sop,1)==-1)
	{
		perror("semop");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s Critical rigion is 3rd time running\n",__FILE__);
	#endif
	sleep(5);
	#ifdef DEBUG
		printf("%s Critical rigion is over\n",__FILE__);
	#endif
	sop.sem_num=2;
	sop.sem_op=-1;
	sop.sem_flg=SEM_UNDO;
	//sop.sem_flg=0;
	//sop.sem_flg=IPC_NOWAIT;
	if(semop(semid,&sop,1)==-1)
	{
		perror("semop");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s Critical rigion is 4th time running\n",__FILE__);
	#endif
	sleep(5);
	#ifdef DEBUG
		printf("%s Critical rigion is over\n",__FILE__);
	#endif
	#ifdef DEBUG
		printf("%s Critical rigion is finish\n",__FILE__);
	#endif

	#ifdef DEBUG
		printf("%s End\n",__FILE__);
	#endif
	return 0;
}
	
