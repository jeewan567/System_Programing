#include"header.h"
#include"declare.h"


int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	int rd=open("./test",O_RDONLY);
	if(rd < 0 )
	{
		perror("read");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s fifo opened:%d\n",__FILE__,rd);
#endif
	char buff[12];
	while(1)
	{
		buff[6]='\0';
		if(read(rd,buff,sizeof(buff))==-1)
		{
			perror("read");
			exit(EXIT_FAILURE);
		}
		if(strncmp(buff,"end",3)==0)
		{
			printf("bye");
			break;
		}
	printf("data:%s",buff);
	}
#ifdef DEBUG
	printf("%s end\n",__FILE__);
#endif
	return 0;
}
	
