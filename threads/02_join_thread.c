#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<pthread.h>
char message[]= "Hello World";
void* myfunction(void* arg)
{
	#ifdef DEBUG
		printf("%s Begin\n",__func__);
	#endif
	#ifdef DEBUG
		printf("%s argument was %s\n",__func__,(char*)arg);
		strcpy(message,"bye");
	#endif
	pthread_exit("tq for the cpu time");
	#ifdef DEBUG
		printf("%s End\n",__func__);
	#endif
	return (void*)message;
}

int main()
{
	#ifdef DEBUG
		printf("%s Begin\n",__func__);
	#endif
	char *str;
	pthread_t th_id;
	int res = pthread_create(&th_id,NULL,myfunction,((void*)message));
	if( res < 0 )
	{
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
		printf("%s Thread is created\n",__func__);
		sleep(3);
		printf("%s Message is now:%s\n",__func__,message);
	#endif
//	sleep(3);
	printf("%s Trying to join threads\n",__func__);
	int jres=pthread_join(th_id,(void*)&str);
	if(jres<0)
	{
		perror("pthrea_join");
		exit(EXIT_FAILURE);
	}
	printf("%s thread joined and return exit code is %s\n",__func__,str);
	#ifdef DEBUG
		printf("%s End\n",__func__);
	#endif
	
	return 0;
}
