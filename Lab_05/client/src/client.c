#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>
#include <process.h>
#include <errno.h>
#include "../msg.h"

int main(int argc, char* argv[]) {
	int coid;
	sqr_msg_t ongoing_msg;
	sqr_msg_t incoming_msg;

	int server_pid, server_chid;

	server_pid = atoi(argv[1]);
	server_chid = atoi(argv[2]);
	printf("server_pid: %d, server_chid: %d", server_pid, server_chid);

	coid = ConnectAttach(0, server_pid, server_chid, _NTO_SIDE_CHANNEL, 0);
	if(coid == -1){
		perror("couldn't connect\n:(");
		return EXIT_FAILURE;
	}
	ongoing_msg.sqr_of_num = 2;
	ongoing_msg.msg_type = SQR_MSG_TYPE;

	MsgSend(coid, &ongoing_msg, sizeof(ongoing_msg), &incoming_msg, sizeof(incoming_msg));
	if(incoming_msg.msg_type == SQR_MSG_TYPE){
	printf("the squared number received from the server is: %f", incoming_msg.sqr_of_num);
	}
	return EXIT_SUCCESS;
}
