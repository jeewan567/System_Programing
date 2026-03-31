#include"header.h"
#include"declare.h"

int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	int id=msgget((key_t)30,0666|IPC_CREAT);
	if(id < 0 )
	{
		perror("msgget");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s queue has been created:%d\n",__FILE__,id);
#endif
#ifdef DEBUG
	printf("%s trying to send data through queue:%d\n",__FILE__,id);
#endif
	test *ptr;
	ptr=malloc(sizeof(test));
	if(!ptr)
	{
		perror("malloc");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s memory allocated\n",__FILE__);
#endif
	char buff[10];
	while(1)
	{
		buff[10]='\0';
		fgets(buff,sizeof(buff),stdin);
		ptr->id=35;
		strcpy(ptr->data,buff);
		if(msgsnd(id,ptr,sizeof(ptr->data),0)==-1)
		{
			perror("msgsnd");
			exit(EXIT_FAILURE);
		}
		if(strncmp(ptr->data,"bye",3)==0)
		{
			printf("Recevied exit for Communication\n");
			break;		
		}
		printf("Data Sent:%s",ptr->data);
	}
	
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}
