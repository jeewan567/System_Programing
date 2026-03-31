#include"header.h"
#include"declare.h"
char data[]="Hello Thread";
void* myfunction(void *arg)
{
	printf("%s Data:%s\n",__func__,(char*)arg);
	strcpy(data,"bye");
	return (void*)data;

}
pthread_t key;

int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	char *ptr;
	int prd=pthread_create(&key,NULL,myfunction,((void*)data));
	if(prd < 0 )
	{
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s thread Created\n",__FILE__);
#endif
	pthread_join(key,(void*)&ptr);
	printf("%s Data now:%s\n",__func__,data);
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}

