#include"header.h"
#include"declare.h"


int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	if(mkfifo("test",0666|O_CREAT)==-1)
	{
		perror("mkfifo");
		exit(EXIT_FAILURE);
	}
	int rd=open("./test",O_WRONLY);
	if(rd < 0 )
	{
		perror("open");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s fifo opened:%d\n",__FILE__,rd);
#endif
	char buff[12];
	while(1)
	{
		buff[12]='\0';
		fgets(buff,sizeof(buff),stdin);

		if(write(rd,buff,strlen(buff))==-1)
		{
			perror("write");
			exit(EXIT_FAILURE);
		}
		if(strncmp(buff,"end",3)==0)
		{
			printf("recevied bye\n");
			break;
		}
	}
#ifdef DEBUG
	printf("%s end\n",__FILE__);
#endif
	return 0;
}
	
