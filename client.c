#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>
#include <unistd.h>

void sendNumber(int coid)
{
    int num;
    int reply;

    printf("Enter number: ");
    scanf("%d", &num);

    MsgSend(
        coid,
        &num,
        sizeof(num),
        &reply,
        sizeof(reply)
    );

    printf("Square received from server = %d\n", reply);
}

void startClient()
{
    int coid;

    coid = ConnectAttach(
        0,
        0,
        1,
        0,
        0
    );

    if(coid == -1)
    {
        perror("ConnectAttach");
        exit(1);
    }

    sendNumber(coid);

    ConnectDetach(coid);
}

int main()
{
    startClient();

    return 0;
}
