#ifndef __header__
#define __header__
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<pthread.h>
#endif

char msg[]="Hello Thread";
void* thread_function(void* arg);


int main()
{
	#ifdef DEBUG
                printf("%s Begin\n",__func__);
        #endif
	pthread_t th_id;
	int res;
	char *str;
	res=pthread_create(&th_id,NULL,thread_function,((void*)msg));
	if(res < 0 )
	{
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}
	#ifdef DEBUG
                printf("%s Thread is Creted & trying to join thread\n",__func__);
        #endif
	res=pthread_join(th_id,((void*)&str));
	if(res < 0 )
	{
		perror("pthread_join");
		exit(EXIT_FAILURE);
	}
	sleep(5);
	#ifdef DEBUG
                printf("%s thread is joined and returned %s\n",__func__,str);
                printf("%s msg is now:%s\n",__func__,msg);
        #endif
	
	#ifdef DEBUG
                printf("%s End\n",__func__);
        #endif
	return 0;

}
void* thread_function( void* arg)
{
	#ifdef DEBUG
                printf("%s Begin\n",__func__);
        #endif
	printf("arg was :%s\n",(char*)arg);
	strcpy(msg,"bye thread");
	pthread_exit("thankyou for your cpu time");
	#ifdef DEBUG
                printf("%s End\n",__func__);
//		exit(EXIT_SUCCESS);
        #endif
	return (void*)msg;
}		
