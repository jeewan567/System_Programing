#include"header.h"
#include"declare.h"

int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	int id = shmget((key_t)30,1024,0666|IPC_CREAT);
	if(id < 0 )
	{
		perror("shmget");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s shared memory has been created:%d\n",__FILE__,id);
#endif
	system("ipcs");
	result *data;
	char *ata=(char*)shmat(id,NULL,0);
	data=(result*)ata;
	char buf[24];
#ifdef DEBUG
	printf("%s Trying to Write Data in Shared Memory\n",__FILE__);
#endif
	while(1)
	{
		buf[24]='\0';
		fgets(buf,sizeof(buf),stdin);
		strcpy(data->buff,buf);
		if(strncmp(data->buff,"bye",3)==0)
		{
			printf("Bye data received for end communication\n");
			break;
		}
		data->pid=getpid();
		printf("pid:%d\n",data->pid);
		printf("Data Sent:%s",data->buff);
	}
	if(shmdt(ata)==-1)
	{
		perror("shmdt");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s memory detached\n",__FILE__);
#endif
	/*
	if(shmctl(id,IPC_RMID,0)==-1)
	{
		perror("shmctl");
		exit(EXIT_FAILURE);
	}	
	system("ipcs");
	*/
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}
