#include"header.h"
#include"declare.h"

int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	int id=msgget((key_t)30,0666|IPC_CREAT);
	if(id < 0 )
	{
		perror("msgget");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s queue has been created:%d\n",__FILE__,id);
#endif
	
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}
