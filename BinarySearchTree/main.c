#include <stdio.h>
#include <stdlib.h>

#include "BinarySearchTree.h"

void insertAtTree(struct Node **pRoot, int value)
{
    struct Node *pAux, *pTail = *pRoot;

    if(*pRoot == NULL)
    {
        struct Node *pNewNode = (struct Node *) malloc(sizeof(struct Node));
        pNewNode->value = value;
        pNewNode->pLeftChild = pNewNode->pRightChild = NULL;
        *pRoot = pNewNode;
        return 0;
    }

    while(pTail != NULL)
    {
        pAux = pTail;
        if(value == pTail->value) return 0;

        if(value < pTail->value)
        {
            pTail = pTail->pLeftChild;
        }
        else if(value > pTail->value)
        {
            pTail = pTail->pRightChild;
        }
    }
    struct Node *pNewNode = (struct Node *) malloc(sizeof(struct Node));
    pNewNode->value = value;
    pNewNode->pLeftChild = pNewNode->pRightChild = NULL;
    
    if(value < pAux->value) pAux->pLeftChild = pNewNode;
    else pAux->pRightChild = pNewNode;
}

struct Node * recursiveInsert(struct Node *pRoot, int value)
{
    struct Node *pNewNode;
    if(pRoot == NULL)
    {
        struct Node *pNewNode = (struct Node *) malloc(sizeof(struct Node));
        pNewNode->value = value;
        pNewNode->pLeftChild = pNewNode->pRightChild = NULL;
        return pNewNode;
    }
    if(value < pRoot->value)
    {
        pRoot->pLeftChild = recursiveInsert(pRoot->pLeftChild, value);
    }
    if(value > pRoot->value)
    {
        pRoot->pRightChild = recursiveInsert(pRoot->pRightChild, value);
    }
    return pRoot;
}

void inOrder(struct Node *pRoot)
{
    if(pRoot)
    {
        inOrder(pRoot->pLeftChild);
        printf("%d ", pRoot->value);
        inOrder(pRoot->pRightChild);
    }
}

struct Node * search(struct Node *pRoot, int value)
{
    while(pRoot != NULL)
    {
        if(value == pRoot->value) return pRoot;

        if(value < pRoot-> value) pRoot = pRoot->pLeftChild;

        if(value > pRoot-> value) pRoot = pRoot->pRightChild;
    }
    return NULL;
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

struct Node * inOrderPredecessor(struct Node *pNode)
{
    while(pNode && pNode->pRightChild != NULL)
    {
        pNode = pNode->pRightChild;
    }
    return pNode;
}

struct Node * inOrderSuccessor(struct Node *pNode)
{
    while(pNode && pNode->pLeftChild != NULL)
    {
        pNode = pNode->pLeftChild;
    }
    return pNode;
}

struct Node * recursiveDeleteNode(struct Node *pRoot, int value)
{
    if(pRoot == NULL) return NULL;

    if(pRoot->pLeftChild == NULL && pRoot->pRightChild == NULL)
    {
        free(pRoot);
        return NULL;
    }

    struct Node * pAux;
    if(value < pRoot->value) pRoot->pLeftChild = recursiveDeleteNode(pRoot->pLeftChild, value);
    else if(value > pRoot->value) pRoot->pRightChild = recursiveDeleteNode(pRoot->pRightChild, value);
    else
    {
        if(getHeight(pRoot->pLeftChild) > getHeight(pRoot->pRightChild))
        {
            pAux = inOrderPredecessor(pRoot->pLeftChild);
            pRoot->value = pAux->value;
            pRoot->pLeftChild = recursiveDeleteNode(pRoot->pLeftChild, pAux->value);
        }
        else
        {
            pAux = inOrderSuccessor(pRoot->pRightChild);
            pRoot->value = pAux->value;
            pRoot->pRightChild = recursiveDeleteNode(pRoot->pRightChild, pAux->value);
        }
    }

    return pRoot;
}

int main()
{
    struct Node *pRoot = NULL; 
    insertAtTree(&pRoot, 10);
    insertAtTree(&pRoot, 5);
    insertAtTree(&pRoot, 20);
    insertAtTree(&pRoot, 8);
    insertAtTree(&pRoot, 30);
    recursiveInsert(pRoot,25);

    printf("\n"); inOrder(pRoot);

    recursiveDeleteNode(pRoot, 20);

    printf("\n"); inOrder(pRoot);

    struct Node *pFound = search(pRoot, 20);
    if(pFound != NULL) printf("\nFound: %d", pFound->value);

    



    return 0;
}
