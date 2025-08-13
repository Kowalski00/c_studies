#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x[5] = {1};
    for(int i = 0; i < 5; i++)
    {
        printf(" %d", x[i]);
    }

    int *pA, *pB;
    pA = (int *)malloc(5*sizeof(int));
    pA[0] = 3;
    pA[1] = 6;
    pA[2] = 9;
    pA[3] = 12;
    pA[4] = 15;

    pB = (int *)malloc(10*sizeof(int));
    for(int i = 0; i < 5; i++)
    {
        pB[i] = pA[i];
    }
    free(pA);
    pA = pB;
    pB = NULL;

    for(int i = 0; i < 5; i++)
    {
        printf(" %d", pA[i]);
    }

    printf("Hello world!\n");
    return 0;
}
