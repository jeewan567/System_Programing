#include"header.h"
#include"declare.h"
int main(int argc, char* argv[])
{
	printf("%s Program Begin\n",__FILE__);
	printf("argc:%d\n",argc);
	int rd = atoi(argv[1]);
	printf("rd:%d\n",rd);
	char buff[6];
	while(1)
	{

	if(read(rd,buff,sizeof(buff))==-1)
	{
		perror("read");
		exit(EXIT_FAILURE);
	}
	printf("data:%s\n",buff);	
	if(strncmp(buff,"end",3)==0)
	{
		printf("recevied bye\n");
		break;
	}
	}
	printf("%s Program End\n",__FILE__);
	return 0;
}
	

