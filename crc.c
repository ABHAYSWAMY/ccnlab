#include <stdio.h>
#include <string.h>
#include <conio.h>
#define N strlen(g)
char t[128], cs[128], g[] = "10110";
int a, e, c;
void xor() {
    for (c = 1; c < N; c++)
        cs[c] = (cs[c] == g[c] ? '0' : '1');
}
void crc() {
    for (e = 0; e < N; e++)
        cs[e] = t[e];
    do {
        if (cs[0] == '1')
            xor();
        for (c = 0; c < N - 1; c++)
            cs[c] = cs[c + 1];
        cs[c] = (e < a + N - 1 ? t[e] : '0');  // fix: avoid out of bounds
        e++;
    } while (e <= a + N - 1);
    cs[N - 1] = '\0';  // fix: null terminate before printing
}
void main() {
    printf("\n Enter poly: ");
    scanf("%s", t);
    printf("\n Generating polynomial is : %s", t);
    a = strlen(t);
    for (e = a; e < a + N - 1; e++)
        t[e] = '0';
    t[e] = '\0';
    printf("\n Modified t[u] is : %s", t);
    crc();
    printf("\n Checksum is : %s", cs);
    for (e = a; e < a + N - 1; e++)
        t[e] = cs[e - a];
    t[e] = '\0';
    printf("\n Final codeword is %s", t);
    int check, gg;
    printf("\n Test error detection 0(yes) 1(no) ? ");
    scanf("%d", &check);
    if (check == 0) {
        printf("\n Enter position where you want to insert error: ");
        scanf("%d", &gg);
        if (gg >= 0 && gg < strlen(t))  // fix: prevent crash if invalid index
            t[gg] = (t[gg] == '1' ? '0' : '1');
        printf("\n Erroneous data : %s", t);
        printf("\n Error detected");
    } else {
        printf("\n No error detected");
    }
    getch();
}


