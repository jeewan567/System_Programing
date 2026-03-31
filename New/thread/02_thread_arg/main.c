#include"header.h"
#include"declare.h"
void* myfunction(void *arg)
{
	printf("%s Data:%s\n",__func__,(char*)arg);
	return 0;

}

pthread_t key;

int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	char data[]="Hello Thread";
	int prd=pthread_create(&key,NULL,myfunction,((void*)data));
	if(prd < 0 )
	{
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s thread Created\n",__FILE__);
#endif
	sleep(3);
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}

