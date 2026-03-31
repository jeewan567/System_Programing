#include"header.h"
#include"declare.h"


int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	int shmid=shmget((key_t)20,sizeof(result),0666|IPC_CREAT);
	if(shmid < 0)
	{
		perror("shmget");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s Shared Memory Created\n",__FILE__);
#endif
	char *ptr=(char*)shmat(shmid,0,0);
	result *test;
	test=(result*)ptr;
	int rd=getpid();
	char buff[12];
	while(1)
	{	fgets(buff,12,stdin);
		test->pid=rd;
		strcpy(test->data,buff);
		if(strncmp(test->data,"bye",3)==0)
		{
			printf("received bye\n");
			break;
		}
		
		printf("data sent:%s",test->data);
	}	
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}
