#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int value;
    struct Node *pNext;
} Node;

typedef struct DoubleNode{
    int value;
    struct Node *pPrevious;
    struct Node *pNext;
} DoubleNode;

struct Node * create(int value[], int size)
{
    int i;
    struct Node *pFirst, *pCurrent, *pLast;

    pFirst = (struct Node *)malloc(sizeof(struct Node));
    pFirst->value = value[0];
    pFirst->pNext = NULL;
    pLast = pFirst;

    for(i = 1; i < size; i++)
    {
        pCurrent = (struct Node *)malloc(sizeof(struct Node));
        pCurrent->value=value[i];
        pCurrent->pNext = NULL;
        pLast->pNext = pCurrent;
        pLast = pCurrent;
    }

    return pFirst;
}

void transverse(struct Node *pNode)
{
    printf("\n Node: \n");
    while( pNode != NULL )
    {
        printf(" %d", pNode->value);
        pNode = pNode->pNext;
    }
}

void recursiveTransverse(struct Node *pNode)
{
    if(pNode != NULL)
    {
        printf(" %d", pNode->value);
        recursiveTransverse(pNode->pNext);
    }
}

void countNodes(struct Node *pNode)
{
    printf("\n Count Node: ");
    int i = 0;
    while( pNode != NULL )
    {
        pNode = pNode->pNext;
        i++;
    }
    printf("%d", i);
}

int recursiveCountNodes(struct Node *pNode)
{
    if(pNode != NULL)
    {
        return recursiveCountNodes(pNode->pNext) + 1;
    }
    else
    {
        return 0;
    }
}

void sumLinkedList(struct Node *pNode)
{
    printf("\n Sum list: ");
    int i = 0;
    while( pNode != NULL )
    {
        i += pNode->value;
        pNode = pNode->pNext;
    }
    printf("%d", i);
}

int recursiveSumLinkedList(struct Node *pNode)
{
    if(pNode != NULL)
    {
        return recursiveSumLinkedList(pNode->pNext) + pNode->value;
    }
    else
    {
        return 0;
    }
}

void getMax(struct Node *pNode)
{
    printf("\n Max value: ");
    int i = 0;
    while( pNode != NULL )
    {
        if(pNode->value > i) i = pNode->value;
        pNode = pNode->pNext;
    }
    printf("%d", i);
}

int recursiveGetMax(struct Node *pNode)
{
    int max = 0;
    if(pNode == NULL)
    {
        return 0;
    }
    max = recursiveGetMax(pNode->pNext);
    return max > pNode->value ? max : pNode->value;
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

struct Node * improvedLinearSearch(struct Node *pNode, int value)
{
    struct Node *pAux, *pFirst = pNode;
    while(pNode != NULL)
    {
        if(value == pNode->value)
        {
            pAux->pNext = pNode->pNext;
            pNode->pNext = pFirst;
            pFirst = pAux;
            return pNode;
        }
        pAux = pNode;
        pNode = pNode->pNext;
    }

    return 0;
}

void insertAtIndex(struct Node **pNode, int index, int value)
{
    int i = 0;
    struct Node *pNewNode, *pAux;
    pNewNode = (struct Node *)malloc(sizeof(struct Node));
    pNewNode->value = value;

    if(index == 0)
    {
        pNewNode->pNext = *pNode;
        *pNode = pNewNode;
        return 0;
    }

    struct Node *pCurrentNode = *pNode;
    while(i < index-1)
    {
        pCurrentNode = pCurrentNode->pNext;
        i++;
    }

    pNewNode->pNext = pCurrentNode->pNext;
    pCurrentNode->pNext = pNewNode;
}

void insertAtLast(struct Node **pNode, int value)
{
    struct Node *pNewNode;
    pNewNode = (struct Node *) malloc(sizeof(struct Node));
    pNewNode->value = value;
    pNewNode->pNext = NULL;

    struct Node *pCurrentNode = *pNode;
    if(pCurrentNode->pNext == NULL)
    {
        pCurrentNode->pNext = pNewNode;
        return 0;
    }

    int i = 0;
    for(; pCurrentNode->pNext != NULL; i++)
    {
        pCurrentNode = pCurrentNode->pNext;
    }
    pCurrentNode->pNext = pNewNode;
}

void insertOnSorted(struct Node **pNode, int value)
{
    struct Node *pNewNode, *pEarlierNode;
    pNewNode = (struct Node *) malloc(sizeof(struct Node));
    pNewNode->value = value;
    pNewNode->pNext = NULL;

    struct Node *pCurrentNode = *pNode;
    if(pCurrentNode->value > value)
    {
        pNewNode->pNext = *pNode;
        *pNode = pNewNode;
        return 0;
    }

    while(pCurrentNode->pNext != NULL && pCurrentNode->value < value)
    {
        pEarlierNode = pCurrentNode;
        pCurrentNode = pCurrentNode->pNext;
    }

    pNewNode->pNext = pEarlierNode->pNext;
    pEarlierNode->pNext = pNewNode;
}

void deleteAtIndex(struct Node **pNode, int index)
{
    struct Node *pNodeToDelete, *pEarlierNode;

    struct Node *pCurrentNode = *pNode;
    if(index == 0)
    {
        pNodeToDelete = pCurrentNode;
        pCurrentNode = pCurrentNode->pNext;
        *pNode = pCurrentNode;
        return 0;
    }

    int i = 0;
    while(i < index-1)
    {
        pEarlierNode = pCurrentNode;
        pCurrentNode = pCurrentNode->pNext;
        i++;
    }

    pEarlierNode->pNext = pCurrentNode->pNext;
    int value = pCurrentNode->value;
    free(pCurrentNode);
}

int isSorted(struct Node **pNode)
{
    struct Node *pCurrentNode = *pNode;
    int minValue = -32768; // min value of a int
    while(pCurrentNode->pNext != NULL)
    {
        if(pCurrentNode->value < minValue) return 0;
        minValue = pCurrentNode->value;
        pCurrentNode = pCurrentNode->pNext;
    }
    return 1;
}

void removeDuplicatesFromSorted(struct Node **pNode)
{
    struct Node *pNextNode, *pCurrentNode = *pNode;
    pNextNode = pCurrentNode->pNext;

    while(pCurrentNode != NULL && pCurrentNode->pNext != NULL)
    {
        if(pCurrentNode->value != pNextNode->value)
        {
            pCurrentNode = pNextNode;
            pNextNode = pNextNode->pNext;
        }
        else
        {
            pCurrentNode->pNext = pNextNode->pNext;
            free(pNextNode);
        }
    }
}

void reverse(struct Node **pNode) //not working
{
    struct Node *pNextNode, *pCurrentNode = *pNode;
    struct Node *pA = NULL, *pB = NULL;

    while(pCurrentNode->pNext != NULL)
    {
        pB = pA;
        pA = *pNode;
        *pNode = (*pNode)->pNext;
        pA->pNext = pB;
    }
    (*pNode) = pA;
}

void concatenate(struct Node **pNode1, struct Node **pNode2)
{
    struct Node *pCurrentNode = *pNode1;
    while(pCurrentNode->pNext != NULL)
    {
        pCurrentNode = pCurrentNode->pNext;
    }

    pCurrentNode->pNext = NULL;
    pCurrentNode->pNext = *pNode2;
    *pNode2 = NULL;
}

void merge(struct Node **pNode1, struct Node **pNode2)
{
    struct Node *pLast, *pFirst;
    struct Node *pCurrentNode1 = *pNode1;
    struct Node *pCurrentNode2 = *pNode2;

    if(pCurrentNode1->value < pCurrentNode2->value)
    {
       pFirst = pCurrentNode1;
    }
    else
    {
        pFirst = pCurrentNode2;
    }

    while(pCurrentNode1 != NULL && pCurrentNode2 != NULL)
    {
        if(pCurrentNode1->value < pCurrentNode2->value)
        {
            pLast = (pCurrentNode1->pNext != NULL) ? pCurrentNode1->pNext : NULL;
            pCurrentNode1->pNext = pCurrentNode2;
            pCurrentNode1 = pLast;
            pLast = NULL;
        }
        else
        {
            pLast = pCurrentNode2->pNext;
            pCurrentNode2->pNext = pCurrentNode1;
            pCurrentNode2 = pLast;
            pLast = NULL;
        }
    }

   *pNode1 = pFirst;
}

void isLooping(struct Node **pNode)
{
    struct Node *pCurrentNode = *pNode;
    struct Node *p1 = pCurrentNode, *p2 = pCurrentNode;

    do
    {
       p1 = p1->pNext; 
       p2 = p2->pNext;
       p2 = p2->pNext;

       if(p1 == p2)
       {
            printf("True");
            return 0;
       }
    } while(p1 != NULL && p2 != NULL);

    printf("False");
}

struct Node * createCircular(int value[], int size)
{
    int i;
    struct Node *pHead, *pCurrent, *pLast;

    pHead = (struct Node *)malloc(sizeof(struct Node));
    pHead->value = value[0];
    pHead->pNext = NULL;
    pLast = pHead;

    for(i = 1; i < size; i++)
    {
        pCurrent = (struct Node *)malloc(sizeof(struct Node));
        pCurrent->value=value[i];
        pCurrent->pNext = NULL;
        pLast->pNext = pCurrent;
        pLast = pCurrent;
    }

    pLast->pNext = pHead;

    return pHead;
}

void transverseCircular(struct Node *pNode)
{
    struct Node *pHead = pNode;
    printf("\n\n Circular List: \n");
    do
    {
        printf(" %d", pNode->value);
        pNode = pNode->pNext;
    } while( pHead != pNode );
}

void insertCircular(struct Node **pNode, int index, int value)
{
    struct Node *pCurrentNode = *pNode, *pHead = *pNode, *pNewNode;
    int i = 0;

    if(index == 0)
    {
        pNewNode = (struct Node *)malloc(sizeof(struct Node));
        pNewNode->value = value;

        while(pCurrentNode->pNext != pHead)
        {
            pCurrentNode = pCurrentNode->pNext;
        }
        pCurrentNode->pNext = pNewNode;
        pNewNode->pNext = pHead;
        *pNode = pNewNode;
        return 0;
    }

    for(i = 0; i < index - 1; i++)
    {
        pCurrentNode = pCurrentNode->pNext;
    }
    pNewNode = (struct Node *)malloc(sizeof(struct Node));
    pNewNode->value = value;
    pNewNode->pNext = pCurrentNode->pNext;
    pCurrentNode->pNext = pNewNode;
}

void deleteCircular(struct Node **pNode, int index)
{
    struct Node *pCurrentNode = *pNode, *pHead = *pNode, *pNewNode;
    int i = 0;

    if(index == 0)
    {
        while(pCurrentNode->pNext != pHead)
        {
            pCurrentNode = pCurrentNode->pNext;
        }
        if(pHead == pCurrentNode)
        {
            free(pHead);
            pHead = NULL;
        }
        else
        {
            pCurrentNode->pNext = pHead->pNext;
            *pNode = pHead->pNext;
            free(pHead);
            pHead = NULL;
        }
        return 0;
    }

    for(i = 0; i < index - 2; i++)
    {
        pCurrentNode = pCurrentNode->pNext;
    }
    
    pCurrentNode->pNext = pCurrentNode->pNext->pNext;
}

struct DoubleNode * createDouble(int value[], int size)
{
    int i;
    struct DoubleNode *pHead, *pCurrent, *pLast;

    pHead = (struct DoubleNode *)malloc(sizeof(struct DoubleNode));
    pHead->value = value[0];
    pHead->pPrevious = NULL;
    pHead->pNext = NULL;
    pLast = pHead;

    for(i = 1; i < size; i++)
    {
        pCurrent = (struct DoubleNode *)malloc(sizeof(struct DoubleNode));
        pCurrent->value=value[i];
        pCurrent->pNext = NULL;
        pCurrent->pPrevious = pLast;
        pLast->pNext = pCurrent;

        pLast = pCurrent;
    }

    return pHead;
}

void insertDouble(struct DoubleNode **pNode, int index, int value)
{
    struct DoubleNode *pCurrentNode = *pNode, *pHead = *pNode, *pNewNode;
    int i = 0;

    if(index == 0)
    {
        pNewNode = (struct DoubleNode *)malloc(sizeof(struct DoubleNode));
        pNewNode->value = value;
      
        pHead->pPrevious = pNewNode;
        pNewNode->pNext = pHead;
        pNewNode->pPrevious = NULL;
        *pNode = pNewNode;
        return 0;
    }

    for(i = 0; i < index - 1; i++)
    {
        pCurrentNode = pCurrentNode->pNext;
    }
    pNewNode = (struct DoubleNode *)malloc(sizeof(struct DoubleNode));
    pNewNode->value = value;
    pNewNode->pNext = NULL;
    pNewNode->pPrevious = pCurrentNode;

    if(pCurrentNode->pNext != NULL)
    {
        pNewNode->pNext = pCurrentNode->pNext;
        struct DoubleNode *pLast = pCurrentNode;
        pCurrentNode = pCurrentNode->pNext;
        pCurrentNode->pPrevious = pNewNode;
        pLast->pNext = pNewNode;
    }
    else
    {
        pCurrentNode->pNext = pNewNode;
    }
}

void transverseDouble(struct DoubleNode *pNode)
{
    printf("\n DoubleNode: \n");
    while( pNode != NULL )
    {
        printf(" %d", pNode->value);
        pNode = pNode->pNext;
    }
}

int getSize(struct Node *pNode)
{
    int i = 0;
    while( pNode != NULL )
    {
        pNode = pNode->pNext;
        i++;
    }
    return i;
}

void getMiddle(struct Node *pNode)
{
    int size = getSize(pNode);

    for(int i = 0; i < size/2; i++)
    {
        pNode = pNode->pNext;
    }
    printf("\nMiddle node value: %d", pNode->value);
}

void findIntersection(struct Node *pNode1, struct Node *pNode2)
{
    while(pNode1 != NULL) 
    {
        pNode1 = pNode1->pNext;
        //push (&pNode1)
    } 
    while(pNode1 != NULL) 
    {
        pNode2 = pNode2->pNext;
        // push (&pNode2)
    }
    //while( stack1() == stact2() )
    //{
        //pPoppedNode = pop stack1  
        //pop stack1
        //pop stack2
    //}
    printf("%d", pNode1->value);
}

int main()
{
    int A[] = {3,5,7,10,15};
    struct Node *pNode = create(A, 5);

    transverse(pNode);
    printf("\n Recursive Node: \n");
    recursiveTransverse(pNode);

    insertAtIndex(&pNode, 3, 9);
    transverse(pNode);
    printf("\n Is looping: ");
    isLooping(&pNode);

    insertAtIndex(&pNode, 0, 2);
    transverse(pNode);

    insertAtLast(&pNode, 15);
    transverse(pNode);

    insertOnSorted(&pNode, 14);
    transverse(pNode);

    //printf("\n\n -- Delete");
    //deleteAtIndex(&pNode, 0);
    //transverse(pNode);

    //printf("\n\n Is sorted: %d", isSorted(&pNode));

    //removeDuplicatesFromSorted(&pNode);
    //transverse(pNode);
    
    //reverse(&pNode);
    //transverse(pNode);

    int B[] = {23,24,25};
    struct Node *pNode2 = create(B, 3);
    concatenate(&pNode, &pNode2);
    transverse(pNode);


    printf("\n Merge: \n");
    int C[] = {1,3,5};
    int D[] = {2,4,6};
    struct Node *pNode3 = create(C, 3);
    struct Node *pNode4 = create(D, 3);
    merge(&pNode4, &pNode3);
    transverse(pNode4);

    int E[] = {1,3,5};
    struct Node *pNode5 = createCircular(E, 3);
    transverseCircular(pNode5);
    printf("\n\n Is looping: ");
    isLooping(&pNode5);

    insertCircular(&pNode5, 0 , 99);
    transverseCircular(pNode5);
    insertCircular(&pNode5, 2 , 98);
    transverseCircular(pNode5);
    
    deleteCircular(&pNode5, 0);
    transverseCircular(pNode5);
    deleteCircular(&pNode5, 2);
    transverseCircular(pNode5);
    
    
    int F[] = {10,20,30,40,50};
    struct DoubleNode *pDoubleNode = createDouble(F, 5);
    transverse(pDoubleNode);
    
    insertDouble(&pDoubleNode, 0 , 99);
    transverseDouble(pDoubleNode);
    insertDouble(&pDoubleNode, 2 , 98);
    transverseDouble(pDoubleNode);
    insertDouble(&pDoubleNode, 7 , 97);
    transverseDouble(pDoubleNode);
    
    getMiddle(pNode);



    //countNodes(pNode);
    //printf("\n Recursive Count Node: %d", recursiveCountNodes(pNode));

    //sumLinkedList(pNode);
    //printf("\n Recursive Sum Linked List: %d", recursiveSumLinkedList(pNode));

    //getMax(pNode);
    //printf("\n Recursive getMax: %d", recursiveGetMax(pNode));

    //struct Node *pFound = linearSearch(pNode, 7);
    //if(pFound != NULL) printf("\n Found: %d ", pFound->value);

    //pFound = improvedLinearSearch(pNode, 7);
    //if(pFound != NULL) printf("\n improved Found: %d ", pFound->value);

    return 0;
}
