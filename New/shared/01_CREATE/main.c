#include"header.h"
#include"declare.h"

int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	int id = shmget((key_t)30,1024,0666|IPC_CREAT);
	if(id < 0 )
	{
		perror("shmget");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s shared memory has been created:%d\n",__FILE__,id);
#endif
	system("ipcs");
	if(shmctl(id,IPC_RMID,0)==-1)
	{
		perror("shmctl");
		exit(EXIT_FAILURE);
	}	
	system("ipcs");
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}
