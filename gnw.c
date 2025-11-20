#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#define MAX_FRAMES 50

int main() {
    int f, W, i, base = 0, next = 0;
    int frames[MAX_FRAMES];

    srand(time(NULL)); // Seed for random

    printf("Enter number of frames to transmit: ");
    scanf("%d", &f);

    printf("Enter window size: ");
    scanf("%d", &W);

    printf("Enter %d frames (as integers): ", f);
    for (i = 0; i < f; i++)
        scanf("%d", &frames[i]);

    printf("\nSliding Window Protocol Transmission:\n\n");

    while (base < f) {
        // Send frames in window
        for (next = base; next < base + W && next < f; next++) {
            printf("Sending frame %d\n", frames[next]);
            sleep(1); // simulate transmission delay
        }

        // Simulate ACK/NACK for frames in window
        for (i = base; i < next; i++) {
            if (rand() % 2 == 1) {  // ACK received
                printf("ACK received for frame %d\n", frames[i]);
            } else {                // NACK → resend
                printf("NACK received for frame %d → Resending window\n", frames[i]);
                sleep(1);
                break;               // break and resend the window starting from base
            }
        }

        // Slide window if all ACKs received
        if (i == next)
            base = next;
        printf("\n");
    }

    printf("All frames transmitted successfully!\n");
    return 0;
}