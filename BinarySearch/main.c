#include <stdio.h>
#include <stdlib.h>

int binarySearch(int value, int *pArray, int length)
{
    int high = length;
    int low = 0;
    int mid = 0;

    while( low <= high )
    {
        mid = (low + high) / 2;
        if(value == pArray[mid])
        {
            return mid;
        }
        else if(value < pArray[mid])
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    return -1;
}

int recursiveBinarySearch(int low, int high, int value, int *pArray)
{
    if(low <= high)
    {
        int mid = (low + high)/2;
        if(value == pArray[mid])
        {
            return mid;
        }
        else if(value < pArray[mid])
        {
            return recursiveBinarySearch(low, mid-1,value, pArray);
        }
        else
        {
            return recursiveBinarySearch(mid+1, high,value, pArray);
        }
    }

    return -1;
}
int main()
{
    int *pArray = (int *)malloc(14*sizeof(int));
    for(int i = 0; i < 14; i++) {
        pArray[i] = i + 2;
    }
    for(int i = 0; i < 14; i++) {
        printf("  %d",pArray[i]);
    }
    //pArray[14] = {2;4;6;8;10;12;14;16;18;20;22;24;26;28};
    int index = binarySearch(6, pArray, 14);
    printf("\nindex: %d", index);
    index = recursiveBinarySearch(0, 14, 6, pArray);
    printf("\nindex recursive: %d", index);
    return 0;
}
