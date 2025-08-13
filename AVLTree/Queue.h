#ifndef Queue_h
#define Queue_h

typedef struct Node
{
    struct Node *pLeftChild;
    int value;
    struct Node *pRightChild;
} Node;

typedef struct Queue
{
    int size;
    int front;
    int rear;
    struct Node **pQueue;
} Queue;

void createQueue(struct Queue *pQ, int size)
{
    pQ->size = size;
    pQ->front = pQ->rear = -1;
    pQ->pQueue = (Node **) malloc(pQ->size * sizeof(Node *));
}

void enqueue(struct Queue *pQ, struct Node *pValue)
{
    if( (pQ->rear + 1) % pQ->size == pQ->front)
    {
        printf("Queue is full.");
        return 0;
    }
    pQ->rear = (pQ->rear + 1) % pQ->size;
    pQ->pQueue[pQ->rear] = pValue;
}

Node * dequeue(struct Queue *pQ)
{
    Node *x = NULL;
    if(pQ->front == pQ->rear)
    {
        printf("Queue is empty.\n");
        return 0;
    }
    pQ->front = (pQ->front + 1) % pQ->size;
    x = pQ->pQueue[pQ->front];
    return x;
}

int isEmpty(struct Queue queue)
{
    return queue.front == queue.rear;
}

#endif