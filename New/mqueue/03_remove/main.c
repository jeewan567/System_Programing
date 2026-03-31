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
	struct msqid_ds info;
	if(msgctl(id,IPC_STAT,&info)==-1)
	{
		perror("msgctl");
		exit(EXIT_FAILURE);
	}
printf("\n===== MESSAGE QUEUE INFORMATION =====\n");

    // Permissions structure
    printf("\n--- IPC PERMISSIONS ---\n");
    printf("Key: %d\n", info.msg_perm.__key);
    printf("Owner UID: %d\n", info.msg_perm.uid);
    printf("Owner GID: %d\n", info.msg_perm.gid);
    printf("Creator UID: %d\n", info.msg_perm.cuid);
    printf("Creator GID: %d\n", info.msg_perm.cgid);
    printf("Access Mode: %o\n", info.msg_perm.mode);

    // Queue statistics
    printf("\n--- QUEUE STATS ---\n");
    printf("Current bytes in queue: %lu\n", info.msg_cbytes);
    printf("Number of messages: %lu\n", info.msg_qnum);
    printf("Maximum bytes allowed: %lu\n", info.msg_qbytes);

    // Process IDs
    printf("\n--- PROCESS INFO ---\n");
    printf("Last sender PID: %d\n", info.msg_lspid);
    printf("Last receiver PID: %d\n", info.msg_lrpid);

    // Time information
    printf("\n--- TIME INFO ---\n");
    printf("Last send time: %s", ctime(&info.msg_stime));
    printf("Last receive time: %s", ctime(&info.msg_rtime));
    printf("Last change time: %s", ctime(&info.msg_ctime));

    printf("\n=====================================\n");
	if(msgctl(id,IPC_RMID,0)==-1)
	{
		perror("msgctl");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s queue has deleted\n",__FILE__);
#endif
	
	
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}
