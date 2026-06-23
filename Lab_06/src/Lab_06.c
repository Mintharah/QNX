#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/neutrino.h>

typedef struct {
    int cmd;
} msgs_t;

typedef struct {
    int status;
} reply_t;

#define CMD_BLINK  1
#define CMD_STOP   2

int send_cmd(int coid, int cmd)
{
    msgs_t   msg;
    reply_t reply;

    msg.cmd = cmd;

    int ret = MsgSend(coid, &msg, sizeof(msg), &reply, sizeof(reply));
    if (ret == -1) {
        perror("MsgSend failed");
        return -1;
    }

    return reply.status;
}

int main(int argc, char *argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <server_pid> <blink|stop>\n", argv[0]);
        return 1;
    }

    pid_t server_pid = atoi(argv[1]);
    char *cmd_str    = argv[2];

    printf("[LED CLIENT] PID=%d  TID=%d\n", getpid(), gettid());
    printf("[LED CLIENT] Connecting to server PID=%d\n", server_pid);

    int coid = ConnectAttach(0, server_pid, 1, _NTO_SIDE_CHANNEL, 0);
    if (coid == -1) {
        perror("ConnectAttach failed");
        return 1;
    }

    printf("[LED CLIENT] Connected  coid=%d\n", coid);

    int cmd = 0;

    if (strcmp(cmd_str, "blink") == 0)
        cmd = CMD_BLINK;
    else if (strcmp(cmd_str, "stop") == 0)
        cmd = CMD_STOP;
    else {
        fprintf(stderr, "[LED CLIENT] Unknown command: %s\n", cmd_str);
        ConnectDetach(coid);
        return 1;
    }

    printf("[LED CLIENT] Sending command: %s\n", cmd_str);

    int status = send_cmd(coid, cmd);

    printf("[LED CLIENT] Server replied with status=%d\n", status);

    ConnectDetach(coid);
    return 0;
}
