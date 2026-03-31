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
	int msgid=msgctl((key_t)25,IPC_RMID,NULL);
	if(msgid < 0)
	{
		perror("msgid");
		exit(EXIT_FAILURE);
	}
	system("ipcs");
	#ifdef DEBUG
		printf("%s End\n",__FILE__);
	#endif
	return 0;
}
