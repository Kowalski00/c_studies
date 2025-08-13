#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int value;
    struct Node *pNext;
} Node;

void swap(int *pNumber1, int *pNumber2)
{
    int temp = *pNumber1;
    *pNumber1 = *pNumber2;
    *pNumber2 = temp;
}

void printArray(int *pArray, int n)
{
    for(int i = 0; i < n; i++) printf("%d ", pArray[i]);
    printf("\n\n");
}

void bubble(int array[], int n)
{
    int i,j;

    for(i = 0; i<n-1; i++)
    {
        for(j = 0; j<n-i-1; j++)
        {
            if(array[j]>array[j+1]) swap(&array[j],&array[j+1]);
        }
    }
}

void bubbleFlag(int array[], int n)
{
    int i,j, flag;

    for(i = 0; i < n-1; i++)
    {
        flag = 0;
        for(j = 0; j<n-i-1; j++)
        {
            if(array[j]>array[j+1])
            {
                swap(&array[j],&array[j+1]);
                flag = 1;
            }
        }
        if(flag == 0) break;
    }
}

void insertion(int array[], int n)
{
    int i, j, currentValue;
    for(i = 0; i < n; i++)
    {
        j = i - 1;
        currentValue = array[i];
        while( j > -1 && array[j] > currentValue)
        {
            array[j+1] = array[j];
            j--;
        }
        array[j+1] = currentValue;
    }
}

void selection(int array[], int n)
{
    int i, j, k;

    for(i = 0; i < n - 1; i++)
    {
        for(j = k = i; j < n; j++)
        {
            if(array[j] < array[k])
            {
                k = j;
            }
        }
        swap(&array[i], &array[k]);
    }
}

int partition(int array[], int low, int high)
{
    int pivot = array[low];
    int i = low, j = high;

    do
    {
        do{i++;} while(array[i] <= pivot);
        do{j--;} while(array[j] > pivot);

        if(i < j) swap(&array[i], &array[j]);
    } while(i < j);


    swap(&array[low], &array[j]);
    return j;
}

void quick(int array[], int low, int high)
{
    int j;
    if(low < high)
    {
        j = partition(array, low, high);
        quick(array, low, j);
        quick(array, j+1, high);
    }
}

void merge(int array[], int low, int mid, int high)
{
    int i,j,k;
    int result[high + 1];
    i = k = low;
    j = mid + 1;

    while(i<=mid && j<=high)
    {
        if(array[i] < array[j])
        {
            result[k++] = array[i++];
        }
        else
        {
            result[k++] = array[j++];
        }
    }

    for(;i<=mid;i++)
    {
        result[k++] = array[i];
    }
    for(;j<=high;j++)
    {
        result[k++] = array[j];
    }

    for(i = low; i <= high; i++)
    {
        array[i] = result[i];
    }
}

void iterativeMerge(int array[], int n)
{
    int passe, i, low, mid, high;

    for(passe = 2; passe <= n; passe = passe * 2)
    {
        for(i = 0; i + passe - 1 < n; i = i + passe)
        {
            low = i;
            high = i + passe - 1;
            mid = (low + high) / 2;
            merge(array, low, mid, high);
        }
    }
    if(passe / 2 < n)
    {
        merge(array, 0, passe / 2 - 1, n);
    }
}
 
void recursiveMerge(int array[], int low, int high)
{
    if(low < high)
    {
        int mid = (low + high) / 2;
        recursiveMerge(array, low, mid);
        recursiveMerge(array, mid + 1, high);
        merge(array, low, mid, high);
    }
}

void count(int array[], int size)
{
    int high = 0;

    for(int i = 0; i < size; i++)
    {
        if(array[i] > high) high = array[i];
    }
    
    int countArray[high+1];
    for(int i = 0; i <= high; i++)
    {
        countArray[i] = 0;
    }

    for(int i = 0; i < size; i++)
    {
        countArray[array[i]]++;
    }

    int j = 0, i = 0;
    while(j <= high)
    {
        if(countArray[j] != 0)
        {
            array[i] = j;
            countArray[j]--;
            i++;
        }
        else
        {
            j++;
        }
    }
}

void shell(int array[], int size)
{
    int gap, i, j;

    for(gap = size / 2; gap > 1; gap /= 2)
    {
        for(i = gap; i < size; i++)
        {
            int temp = array[i];
            j = gap - i;
            while(j > 0 && array[j] > temp)
            {
                array[j+gap] = array[j];
                j = j - gap;
            }
            array[j - gap] = temp;
        }
    }
}

int main()
{
    int a[] = {3,7,9,10,6,5,12,4,11,2};
    int n = 10;
    printf("bubble:\n");
    bubble(a,10);
    printArray(&a,10);

    printf("bubble with flag:\n");
    int b[] = {3,7,9,10,6,5,12,4,11,2};
    bubbleFlag(b,10);
    printArray(&b,10);

    printf("insertion:\n");
    int c[] = {3,7,9,10,6,5,12,4,11,2};
    insertion(c,10);
    printArray(&c,10);

    printf("selection:\n");
    int d[] = {3,7,9,10,6,5,12,4,11,2};
    selection(d,10);
    printArray(&d,10);

    printf("quick:\n");
    int e[] = {11,13,7,12,16,9,24,5,10,3};
    quick(e,0,10);
    printArray(&e,10);
    
    printf("iterative merge:\n");
    int f[] = {11,13,7,12,16,9,24,5,10,3};
    iterativeMerge(f,10); // something's wrong
    printArray(&f,10);
    
    printf("recursive merge:\n");
    int g[] = {11,13,7,12,16,9,24,5,10,3};
    recursiveMerge(g,0,9);
    printArray(&g,10);
    
    printf("count:\n");
    int h[] = {11,13,7,11,16,9,24,5,10,3};
    count(h,10);
    printArray(&h,10);
    
    printf("shell:\n");
    int j[] = {11,13,7,11,16,9,24,5,10,3};
    count(j,10);
    printArray(&j,10);

    return 0;
}
