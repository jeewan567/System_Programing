#include"header.h"
#include"declare.h"
void* myfunction(void *arg)
{
	return 0;

}

pthread_t key;

int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	int prd=pthread_create(&key,NULL,myfunction,NULL);
	if(prd < 0 )
	{
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s thread Created\n",__FILE__);
#endif

#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}

