#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define w 1

int main()
{
    int i, f, frames[50];
    printf("\nEnter number of frames to transmit: ");
    scanf("%d", &f);
    printf("\nEnter %d frames: ", f);
    for(i = 1; i <= f; i++)
        scanf("%d", &frames[i]);

    srand(time(NULL)); // Seed random number generator

    printf("\nWith stop and wait protocol the frames will be sent in the following manner (assuming no corruption of frames)\n\n");
    printf("After sending %d frame at each stage sender waits for acknowledgement sent by the receiver\n\n", w);
    printf("if error occur negative acknowledge is detected same frame is resend back\n");

    i = 1;
    while (i <= f)
    {
        if ((rand() % 2) == 1)  // Frame sent successfully
        {
            printf("Frame %d sent: %d\n", i, frames[i]);
            printf("Acknowledgement of above frame is received by sender\n\n");
            i++;  // move to next frame
        }
        else  // Frame lost or corrupted
        {
            printf("Negative Acknowledge received. Resending frame %d: %d\n", i, frames[i]);
            // don't increment i, resend same frame
        }
    }
    return 0;
}