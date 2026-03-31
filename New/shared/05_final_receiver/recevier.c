#include"../05_final_sender/header.h"
#include"../05_final_sender/declare.h"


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
	char buff[12];
	while(1)
	{
		printf("pid:%d\n",test->pid);
		printf("data sent:%s\n",test->data);
		if(strncmp(test->data,"bye",3)==0)
		{
			printf("received bye\n");
			break;
		}
		
	}	
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}
