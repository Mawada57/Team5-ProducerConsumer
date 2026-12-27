#include <stdio.h>
#include <mqueue.h>
#include <errno.h>

int consumer(mqd_t mq, int N)
{
    int number;

    for (int i = 0; i < N; i++)
    {
        ssize_t received;

        do {
            received = mq_receive(
                mq, (char *)&number,
                sizeof(number), NULL
            );
        } while (received == -1 && errno == EINTR);

        if (received == -1)
        {
            perror("mq_receive");
            mq_close(mq);
            return 1;
        }

        printf("Consumer received: %d\n", number);
        fflush(stdout);
    }

    mq_close(mq);

    return 0;
}
