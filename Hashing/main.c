#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int value;
    struct Node *pNext;
} Node;

void insertOnSorted(struct Node **pNode, int value)
{
    struct Node *pNewNode, *pEarlierNode = NULL, *pCurrentNode = *pNode;
    pNewNode = (struct Node *) malloc(sizeof(struct Node));
    pNewNode->value = value;
    pNewNode->pNext = NULL;

    if(*pNode == NULL)
    {
        *pNode = pNewNode;
    }
    else
    {
        while(pCurrentNode && pCurrentNode->value < value)
        {
            pEarlierNode = pCurrentNode;
            pCurrentNode = pCurrentNode->pNext;
        }

        if(pCurrentNode == *pNode)
        {
            pNewNode->pNext = (*pNode)->pNext;
            (*pNode) = pNewNode;
        }
        else
        {
            pNewNode->pNext = pEarlierNode->pNext;
            pEarlierNode->pNext = pNewNode;
        }
    }
}

struct Node * linearSearch(struct Node *pNode, int value)
{
    while(pNode != NULL)
    {
        if(value == pNode->value) return pNode;
        pNode = pNode->pNext;
    }

    return NULL;
}

int hash(int key)
{
    return key % 10;
}

void insertChain(struct Node *pHash[], int key)
{
    int index = hash(key);
    insertOnSorted( &pHash[index], key);
}

int probe(int table[], int key, int size)
{
    int index = hash(key);

    int i = 0;

    while( table[index+i] % size != 0)
    {
        i++;
    }

    return index+i % size;
}

void insertLinear(int table[], int key, int size)
{
    int index = hash(key);

    if(table[index] != 0 )
    {
        index = probe(table, key, size);
    }

    table[index] = key;
}

int searchLinearProbe(int table[], int key, int size)
{
    int index = hash(key);
    int i = 0;

    while( table[(index + i) % size] != key)
    {
        i++;
    }

    return (index+i) % size;
}

int main()
{
    struct Node *pHashTable[10];

    for(int i = 0; i<10; i++) pHashTable[i] = NULL;

    // CHAINING
    insertChain(pHashTable, 12);
    insertChain(pHashTable, 22);
    insertChain(pHashTable, 42);
    insertChain(pHashTable, 52);

    struct Node *result = linearSearch(pHashTable[hash(22)], 22);
    printf("Find for 22: %d ", result->value);

    // END CHAINING

    // LINEAR PROBING

    int hashTable[10] = {0}, size = 10;

    insertLinear(hashTable, 12, size);
    insertLinear(hashTable, 25, size);
    insertLinear(hashTable, 35, size);
    insertLinear(hashTable, 26, size);
    
    int r = searchLinearProbe(hashTable, 35, size);
    printf("\nFind for 35, found at index: %d ", r);

    // END LINEAR PROBING

    return 0;
}
