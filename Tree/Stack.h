#include "Queue.h"

#ifndef Stack_h
#define Stack_h

typedef struct Stack
{
    int size;
    int top;
    struct Node **pNode;
} Stack;

void createStack(struct Stack *pStack,int size)
{
    pStack->size = size;
    pStack->top = -1;
    pStack->pNode = (struct Node **) malloc(pStack->size * sizeof(struct Node *));
}

void push(struct Stack *pStack, struct Node *pNode)
{
    if(pStack->top == pStack->size - 1) 
    {
        printf("\n Stack overflow - full");
        return 0;
    }
    pStack->top++;
    pStack->pNode[pStack->top] = pNode;
}

struct Node * pop(struct Stack *pStack)
{
    struct Node *pAuxNode = NULL;

    if(pStack->top == -1)
    {
        printf("Stack underflow \n");
        return 0;
    }

    pAuxNode = pStack->pNode[pStack->top--];
    return pAuxNode;
}

int isStackEmpty(struct Stack stack)
{
    if(stack.top == -1) return 1;
    return 0;
}

int isStackFull(struct Stack stack)
{
    return stack.top == stack.size - 1;
}

#endif