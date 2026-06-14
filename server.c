#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>

void processRequest(int rcvid, int number)
{
    int result = number * number;

    printf("Server received: %d\n", number);

    MsgReply(rcvid, 0, &result, sizeof(result));
}

void startServer()
{
    int chid;
    int rcvid;
    int number;

    chid = ChannelCreate(0);

    if(chid == -1)
    {
        perror("ChannelCreate");
        exit(1);
    }

    printf("Server Channel ID = %d\n", chid);
    printf("Waiting for client...\n");

    while(1)
    {
        rcvid = MsgReceive(
            chid,
            &number,
            sizeof(number),
            NULL
        );

        if(rcvid > 0)
        {
            processRequest(rcvid, number);
        }
    }
}

int main()
{
    startServer();

    return 0;
}
