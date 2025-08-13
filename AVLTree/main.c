#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    struct Node *pLeftChild;
    struct Node *pRightChild;
    int value;
    int height;
} Node;

int getNodeHeight(struct Node *pNode)
{
    int leftSubtreeHeigth, rightSubtreeHeight;
    leftSubtreeHeigth = (pNode && pNode->pLeft) ? pNode->pLeft->height : 0;
    rightSubtreeHeight = (pNode && pNode->pRight) ? pNode->pRight->height : 0;

    return leftSubtreeHeigth > rightSubtreeHeight ? leftSubtreeHeigth + 1 : rightSubtreeHeight + 1;
}

int getBalanceFactor(struct Node *pNode)
{
    int leftSubtreeHeigth, rightSubtreeHeight;
    leftSubtreeHeigth = (pNode && pNode->pLeft) ? pNode->pLeft->height : 0;
    rightSubtreeHeight = (pNode && pNode->pRight) ? pNode->pRight->height : 0;

    return leftSubtreeHeigth - rightSubtreeHeight;
}

struct Node * performRotationLL(struct Node *pNode, struct Node **pRootNode)
{
    struct Node * pLeftChild = pNode->pLeft;
    struct Node * pRightChildOfLeftChild = pLeftChild->pRight;

    pLeftChild->pRight = pNode;
    pNode->pLeft = pRightChildOfLeftChild;
    pNode->height = getNodeHeight(pNode);
    pLeftChild->height = getNodeHeight(pLeftChild);

    if((*pRootNode) == pNode) pRootNode = pLeftChild;

    return pLeftChild;
}

struct Node * performRotationLR(struct Node *pNode, struct Node **pRootNode)
{
    struct Node * pLeftChild = pNode->pLeft;
    struct Node * pRightChildOfLeftChild = pLeftChild->pRight;

    pLeftChild->pRight = pRightChildOfLeftChild->pLeft;
    pNode->pLeft = pRightChildOfLeftChild->pRight;

    pRightChildOfLeftChild->pLeft = pLeftChild;
    pRightChildOfLeftChild->pRight = pNode;

    pNode->height = getNodeHeight(pNode);
    pLeftChild->height = getNodeHeight(pLeftChild);
    pRightChildOfLeftChild->height = getNodeHeight(pRightChildOfLeftChild);

    if(pRootNode == pNode) pRootNode = pRightChildOfLeftChild;

    return pRightChildOfLeftChild;
}

struct Node * performRotationRR(struct Node *pNode, struct Node * pRootNode)
{
    return NULL;
}

struct Node * performRotationRL(struct Node *pNode, struct Node * pRootNode)
{
    return NULL;
}

struct Node * rightInsert(struct Node **pNode, int value)
{
    struct Node * pNewNode = NULL;

    if((*pNode) == NULL)
    {
        *pNode = (struct Node *) malloc(sizeof(struct Node));
        (*pNode)->value = value;
        (*pNode)->height = 1;
        (*pNode)->pLeft = (*pNode)->pRight = NULL;
        return (*pNode);
    }

    if(value < (*pNode)->value)
    {
        (*pNode)->pLeft = rightInsert(&((*pNode)->pLeft), value);
    }
    if(value > (*pNode)->value)
    {
        (*pNode)->pRight = rightInsert(&((*pNode)->pRight), value);
    }

    (*pNode)->height = getNodeHeight((*pNode));

    if(getBalanceFactor((*pNode)) == 2 && getBalanceFactor((*pNode)->pLeft) == 1)
    {
        return performRotationLL((*pNode), pNode);
    }
    else if(getBalanceFactor((*pNode)) == 2 && getBalanceFactor((*pNode)->pLeft) == -1)
    {
        return performRotationLR((*pNode), pNode);
    }
    else if(getBalanceFactor((*pNode)) == -2 && getBalanceFactor((*pNode)->pRight) == -1)
    {
        return performRotationRR((*pNode), pNode);
    }
    else if(getBalanceFactor((*pNode)) == -2 && getBalanceFactor((*pNode)->pRight) == 1)
    {
        return performRotationRL((*pNode), pNode);
    }

    return (*pNode);
}

void preOrder(struct Node *pRoot)
{
    if(pRoot)
    {
        printf("%d ", pRoot->value);
        preOrder(pRoot->pLeft);
        preOrder(pRoot->pRight);
    }
}

void inOrder(struct Node **pRoot)
{
    if(pRoot)
    {
        preOrder((*pRoot)->pLeft);
        printf("%d ", (*pRoot)->value);
        preOrder((*pRoot)->pRight);
    }
}

void generateAVLTree(struct Node **pRoot)
{

}

int main()
{

    struct Node *pRootNode = NULL;
    pRootNode = rightInsert(&pRootNode, 10);
    pRootNode = rightInsert(&pRootNode, 5);
    pRootNode = rightInsert(&pRootNode, 2);

    printf("inOrder: "); inOrder(&pRootNode); printf("\n");
    printf("preOrder: "); preOrder(pRootNode); printf("\n");


    return 0;
}
