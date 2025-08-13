#include <stdio.h>
#include <stdlib.h>

// BINARY HEAP

// [0 10 20 | 30 25 5 40 35]
// ^  heap  ^
//          ^  out of heap ^
// ^         array         ^

void insert(int array[], int indexToInsert)
{
    int aux, indexOfArray = indexToInsert;

    aux = array[indexToInsert];

    while( indexOfArray > 1 && aux > array[indexOfArray/2] )
    {
        array[indexOfArray] = array[indexOfArray/2];
        indexOfArray = indexOfArray/2;
    }
    array[indexOfArray] = aux;
}

void createHeap()
{
    int array[] = {0, 10, 20, 30, 25, 5, 40, 35};
    for(int i = 2; i <= 7; i++)
    {
        insert(array, i);
    }
}

void delete(int array[], int index)
{
    int value, i, j;

    value = array[index];

    array[1] = array[index];

    i = 1;
    j = 2 * i;

    while(j < index - 1)
    {
        if(array[j+1] > array[j]) j = j + 1;

        if(array[i] < array[j])
        {
            int aux = array[i];
            array[i] = array[j];
            array[j] = aux;
            i = j;
            j = 2 * j;
        }
        else break;
    }
}

int deleteFirstElement(int heap[], int sizeOfHeap)
{
    int i, j, lastValue, firstValue;

    firstValue = heap[1];
    lastValue = heap[sizeOfHeap];
    heap[sizeOfHeap] = firstValue;
    heap[1] = lastValue;

    i = 1;
    j = 2 * i;

    while(j < sizeOfHeap - 1)
    {
        if(heap[j+1] > heap[j]) j = j + 1;

        if(heap[i] < heap[j])
        {
            int aux = heap[i];
            heap[i] = heap[j];
            heap[j] = aux;
            i = j;
            j = 2 * j;
        }
        else break;
    }

    return firstValue;
}

int main()
{
    int heap[] = {0,10,20,30,25,5,40,35}; // 40 25 35 10 5 20 30
    int heapSize = 7;

    for(int i = 2; i <= heapSize; i++)
    {
        insert(heap, i);
    }

    for(int i = 7; i > 1; i--)
    {
        printf("Deleted value: %d\n", deleteFirstElement(heap,i));
    }

    //printf("Deleted value: %d\n", deleteFirstElement(heap,7));
    //printf("Deleted value: %d\n", deleteFirstElement(heap,6));

    for(int i = 1; i <= heapSize; i++)
    {
        //if(i == (heapSize - 1) ) printf(" | ");
        printf(" %d", heap[i]);
    }


    return 0;
}
