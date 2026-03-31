#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/msg.h>

int main()
{
	#ifdef DEBUG
		printf("%s Begin\n",__FILE__);
	#endif
	int msgid=msgget((key_t)25,IPC_CREAT|0666);
	if(msgid==-1)
	{
		perror("msgid");
		exit(EXIT_FAILURE);
	}
	system("ipcs");
	/*
	msgctl(msgid,IPC_RMID,NULL);
	system("ipcs");
	*/
	#ifdef DEBUG
		printf("%s End\n",__FILE__);
	#endif
	return 0;
}
