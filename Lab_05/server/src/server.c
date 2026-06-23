#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>
#include <process.h>
#include <errno.h>
#include "../msg.h"

int main(void) {
	int chid;
	rcvid_t rcvid;
	sqr_msg_t msg, reply_msg;
	int pid;

	chid = ChannelCreate(0);
	if(chid == -1){
		perror("couldn't create channel\n");
		return EXIT_FAILURE;
	}

	pid = getpid();
	printf("the pid: %d, chid: %d\n", pid, chid);
	while(1){
		rcvid = MsgReceive(chid, &msg, sizeof(msg), NULL);
		if(rcvid == -1){
			perror("invalid message\n");
			return EXIT_FAILURE;
		}
		if(msg.msg_type == SQR_MSG_TYPE){
			sqr_msg_t reply_msg;
			reply_msg.sqr_of_num = (msg.sqr_of_num * msg.sqr_of_num);
			printf("the squared number %f is now: %f on the server\n", msg.sqr_of_num, reply_msg.sqr_of_num);
		}
		MsgReply(rcvid, EOK, &reply_msg, sizeof(reply_msg));
	}
	return EXIT_SUCCESS;
}
