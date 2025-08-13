#include <stdio.h>
#include <stdlib.h>

#include "Queue.h"
#include "Stack.h"

void createTree(struct Node **pRoot)
{
    struct Node *p, *t;
    int rootValue, childValue;
    struct Queue queue;
    createQueue(&queue, 100);
    printf("Enter root value: ");
    scanf("%d", &rootValue);

    *pRoot = (struct Node *) malloc(sizeof(struct Node));
    (*pRoot)->value = rootValue;
    (*pRoot)->pLeftChild = (*pRoot)->pRightChild = NULL;
    enqueue(&queue, (*pRoot));

    while(!isEmpty(queue))
    {
        p = dequeue(&queue);
        printf("Enter left child of %d: ", p->value);
        scanf("%d", &childValue);
        if(childValue != -1)
        {
            t = (struct Node *) malloc(sizeof(struct Node));
            t->value = childValue;
            t->pLeftChild = t->pRightChild = NULL;
            p->pLeftChild = t;
            enqueue(&queue, t);
        }
        printf("Enter right child of %d: ", p->value);
        scanf("%d", &childValue);
        if(childValue != -1)
        {
            t = (struct Node *) malloc(sizeof(struct Node));
            t->value = childValue;
            t->pLeftChild = t->pRightChild = NULL;
            p->pRightChild = t;
            enqueue(&queue, t);
        }
    }
}

void preOrder(struct Node *pRoot)
{
    if(pRoot)
    {
        printf("%d ", pRoot->value);
        preOrder(pRoot->pLeftChild);
        preOrder(pRoot->pRightChild);
    }
}

void inOrder(struct Node *pRoot)
{
    if(pRoot)
    {
        preOrder(pRoot->pLeftChild);
        printf("%d ", pRoot->value);
        preOrder(pRoot->pRightChild);
    }
}

void postOrder(struct Node *pRoot)
{
    if(pRoot)
    {
        preOrder(pRoot->pLeftChild);
        preOrder(pRoot->pRightChild);
        printf("%d ", pRoot->value);
    }
}

void iterativePreOrder(struct Node *pRoot)
{
    struct Stack stack;
    createStack(&stack, 100);

    while(pRoot ||  !isStackEmpty(stack))
    {
        if(pRoot)
        {
            printf("%d ",pRoot->value);
            push(&stack, pRoot);
            pRoot = pRoot->pLeftChild;
        }
        else
        {
            pRoot = pop(&stack);
            pRoot = pRoot->pRightChild;
        }
    }
}

void iterativeInOrder(struct Node *pRoot)
{
    struct Stack stack;
    createStack(&stack, 100);

    while(pRoot ||  !isStackEmpty(stack))
    {
        if(pRoot)
        {
            push(&stack, pRoot);
            pRoot = pRoot->pLeftChild;
        }
        else
        {
            pRoot = pop(&stack);
            printf("%d ",pRoot->value);
            pRoot = pRoot->pRightChild;
        }
    }
}

void levelOrder(struct Node *pNode)
{
    struct Queue queue;
    createQueue(&queue, 100);
    printf("%d ", pNode->value);
    enqueue(&queue, pNode);
    while(!isEmpty(queue))
    {
        pNode = dequeue(&queue);
        if(pNode->pLeftChild)
        {
            printf("%d ", pNode->pLeftChild->value);
            enqueue(&queue, pNode->pLeftChild);
        }
        if(pNode->pRightChild)
        {
            printf("%d ", pNode->pRightChild->value);
            enqueue(&queue, pNode->pRightChild);
        }
    }
}

int countNodes(struct Node *pRoot)
{
    if(pRoot)
    {
        return countNodes(pRoot->pLeftChild) + countNodes(pRoot->pRightChild) + 1;
    }
    return 0;
}

int getHeight(struct Node *pRoot)
{
    int rightNodes = 0, leftNodes = 0;
    if(pRoot == 0) return 0;

    leftNodes = getHeight(pRoot->pLeftChild);
    rightNodes = getHeight(pRoot->pRightChild);

    if(leftNodes > rightNodes) return leftNodes + 1;
    else return rightNodes + 1;
}

int countLeafNodes(struct Node *pRoot)
{
    if(pRoot)
    {
        int leftNodes = countNodes(pRoot->pLeftChild);
        int rightNodes = countNodes(pRoot->pRightChild);
        if(pRoot->pLeftChild != NULL && pRoot->pRightChild != NULL)
        {
            return leftNodes + rightNodes + 1;
        }
        else
        {
            return leftNodes + rightNodes;
        }
    }
    return 0;
}

int countInternalNodes(struct Node *pRoot)
{
    if(pRoot)
    {
        int leftNodes = countNodes(pRoot->pLeftChild);
        int rightNodes = countNodes(pRoot->pRightChild);
        if(pRoot->pLeftChild != NULL || pRoot->pRightChild != NULL)
        {
            return leftNodes + rightNodes + 1;
        }
        else
        {
            return leftNodes + rightNodes;
        }
    }
    return 0;
}

int main()
{
    struct Node *pRoot = NULL;

    createTree(&pRoot);
    printf("preOrder: "); preOrder(pRoot); printf("\n");
    printf("inOrder: "); inOrder(pRoot); printf("\n");
    printf("postOrder: "); postOrder(pRoot); printf("\n"); 
    printf("Iterative preOrder: "); iterativePreOrder(pRoot); printf("\n"); 
    printf("Iterative inOrder: "); iterativeInOrder(pRoot); printf("\n"); 
    printf("level Order: "); levelOrder(pRoot); printf("\n"); 

    printf("Count: %d", countNodes(pRoot)); printf("\n");
    printf("Height: %d", getHeight(pRoot)); printf("\n");

    printf("Count Leaf Nodes: %d", countLeafNodes(pRoot)); printf("\n");
    printf("Count Internal Nodes: %d", countInternalNodes(pRoot)); printf("\n");


    return 0;
}
