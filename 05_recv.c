#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/msg.h>
typedef struct
{
	long id;
	char mgtext[];
}st;
int main()
{
	#ifdef DEBUG
		printf("%s Begin\n",__FILE__);
	#endif
	st *dt;
	dt=malloc(sizeof(st)+13);
	//dt->id=30;
	//char buff[13]="Jeewan Rawat";
	//strcpy(dt->msgtext,buff);
	//printf("dt.msg:%s\n",dt->msgtext);
	int msgid=msgget((key_t)25,IPC_CREAT|0666);
	if(msgid==-1)
	{
		perror("msgid");
		exit(EXIT_FAILURE);
	}
//	system("ipcs");
	int msgrid=msgrcv(msgid,dt,13,30,0);
	if(msgrid==-1)
	{
		perror("msgsnd");
		exit(EXIT_FAILURE);
	}
	printf("mgtext:%s\n",dt->mgtext);
//	msgctl(msgid,IPC_RMID,NULL);
//	system("ipcs");
	#ifdef DEBUG
		printf("%s End\n",__FILE__);
	#endif
	return 0;
}
