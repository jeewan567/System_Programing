#include"header.h"
#include"declare.h"
int main()
{
	printf("%s Program Begin\n",__FILE__);
	int arr[2];
	pipe(arr);
	char buff[6];
	pid_t fd;
	fd=fork();
	switch(fd)
	{

		case -1:
			perror("fork");
			exit(EXIT_FAILURE);
			
		case 0:
				sleep(10);
				printf("child running\n");
				char cbuff[4];
				sprintf(cbuff,"%d",arr[0]);
				execl("./reader","reader",cbuff,NULL);
		default:
		
				while(1)
        			{
                		if(fgets(buff,sizeof(buff),stdin)==-1)
                		{
                        		perror("fgets");
                        		exit(EXIT_FAILURE);
               			 }
                		if(write(arr[1],buff,sizeof(buff))==-1)
                		{
                        		perror("write");
                        		exit(EXIT_FAILURE);
                		}
                		if(strncmp(buff,"end",3)==0)
               	 		{
                        		printf("bye\n");
                        		break;
               		 	}
       				}
	}	
	printf("%s Program End\n",__FILE__);
	return 0;
}
	

