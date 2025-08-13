#include <stdio.h>
#include <stdlib.h>

typedef struct Queue
{
    int size;
    int front;
    int rear;
    int *pArray;
} Queue;

typedef struct Node
{
    int *pNext;
    int value;
} Node;

typedef struct QueueLL
{
    Node *pFront;
    Node *pRear;
} QueueLL;

void create(struct Queue *pQ, int size)
{
    pQ->size = size;
    pQ->front = pQ->rear = -1;
    pQ->pArray = (int *) malloc(pQ->size * sizeof(int));
}

void enqueue(struct Queue *pQ, int value)
{
    if(pQ->rear == pQ->size - 1)
    {
        printf("Queue is full.");
        return 0;
    }
    pQ->rear++;
    pQ->pArray[pQ->rear] = value;
}

int dequeue(struct Queue *pQ)
{
    int x = -1;
    if(pQ->front == pQ->rear)
    {
        printf("Queue is empty.");
        return 0;
    }
    pQ->front++;
    x = pQ->pArray[pQ->front];
    return x;
}

void display(struct Queue *pQ)
{
    for(int i = pQ->front + 1; i <= pQ->rear; i++)
    {
        printf("%d ",pQ->pArray[i]);
    }
    printf("\n");
}

void createC(struct Queue *pQ, int size)
{
    pQ->size = size;
    pQ->front = pQ->rear = 0;
    pQ->pArray = (int *) malloc(pQ->size * sizeof(int));
}

void enqueueC(struct Queue *pQ, int value)
{
    if( (pQ->rear + 1) % pQ->size == pQ->front)
    {
        printf("Queue is full.\n");
        return 0;
    }
    pQ->rear = (pQ->rear + 1) % pQ->size;
    pQ->pArray[pQ->rear] = value;
}

int dequeueC(struct Queue *pQ)
{
    int x = -1;
    if(pQ->front == pQ->rear)
    {
        printf("Queue is empty.\n");
        return 0;
    }
    pQ->front = (pQ->front + 1) % pQ->size;
    x = pQ->pArray[pQ->front];
    return x;
}

void displayC(struct Queue *pQ)
{
    int i = pQ->front + 1;

    do
    {
        printf("%d ",pQ->pArray[i]);
        i = (i+1) % pQ->size;
    } while( i != (pQ->rear + 1) % pQ->size);
    printf("\n");
}

void enqueueLL(struct QueueLL *pQ, int value)
{
    struct Node *newNode = (struct Node *) malloc(sizeof(struct Node));

    if( newNode == NULL)
    {
        printf("Queue is full.\n");
        return 0;
    }
    newNode->value = value;
    newNode->pNext = NULL;
    if(pQ->pFront == NULL)
    {
        pQ->pFront = pQ->pRear = newNode;
    }
    else
    {
        pQ->pRear->pNext = newNode;
        pQ->pRear = newNode;
    }
}

int dequeueLL(struct QueueLL *pQ)
{
    int x = -1;
    struct Node *pNode;
    if(pQ->pFront == NULL)
    {
        printf("Queue is empty.\n");
        return 0;
    }
    x = pQ->pFront->value; 
    pNode = pQ->pFront;
    pQ->pFront = pQ->pFront->pNext;
    free(pNode);
    return x;
}

void displayLL(struct QueueLL *pQ)
{
    struct Node *pNode = pQ->pFront;
    while(pNode)
    {
        printf("%d ",pNode->value);
        pNode = pNode->pNext;
    }
    printf("\n");
}

int main()
{
    struct Queue q;
    createC(&q,5);
    enqueueC(&q, 10);
    enqueueC(&q, 20);
    enqueueC(&q, 30);
    enqueueC(&q, 40);
    enqueueC(&q, 50);
    enqueueC(&q, 60);
    displayC(&q);

    dequeueC(&q);
    displayC(&q);

    struct QueueLL qll;
    qll.pFront = qll.pRear = NULL;
    enqueueLL(&qll, 10);
    enqueueLL(&qll, 20);
    enqueueLL(&qll, 30);
    enqueueLL(&qll, 40);
    enqueueLL(&qll, 50);
    enqueueLL(&qll, 60);
    displayLL(&qll);
    dequeueLL(&qll);
    displayLL(&qll);
    return 0;
}
