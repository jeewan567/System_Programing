#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/msg.h>
typedef struct
{
	long id;
	char msgtext[];
}st;
int main()
{
	#ifdef DEBUG
		printf("%s Begin\n",__FILE__);
	#endif
	st *dt;
	dt=malloc(sizeof(st));
	dt->id=30;
	char buff[13]="Jeewan Rawat";
	strcpy(dt->msgtext,buff);
	printf("dt.msg:%s\n",dt->msgtext);
	int msgid=msgget((key_t)25,IPC_CREAT|0666);
	if(msgid==-1)
	{
		perror("msgid");
		exit(EXIT_FAILURE);
	}
//	system("ipcs");
	int msgsid=msgsnd(msgid,dt,13,0);
	if(msgsid==-1)
	{
		perror("msgsnd");
		exit(EXIT_FAILURE);
	}
	/*
	dt->id=35;
	char buf[13]="Ashu Rawat";
	strcpy(dt->msgtext,buf);
	printf("dt.msg:%s\n",dt->msgtext);
	msgsid=msgsnd(msgid,dt,13,0);
	if(msgsid==-1)
	{
		perror("msgsnd");
		exit(EXIT_FAILURE);
	}

//	msgctl(msgid,IPC_RMID,NULL);
//	system("ipcs");
	*/
	#ifdef DEBUG
		printf("%s End\n",__FILE__);
	#endif
	return 0;
}
