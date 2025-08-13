#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    int column;
    struct Node *pNext
} Node;

typedef struct Sparse
{
    int row;
    int column;
    struct Node *pNode;
    struct Node *pNextSparseNode;
} Sparse;

struct Sparse * createSparse()
{
    int totalNumbers, columns, lastRow = -1;
    printf("Insert columns of matrix: ");
    scanf("%d", &columns);
    printf("Insert total numbers: ");
    scanf("%d", &totalNumbers);
        
    struct Sparse *pHeadNode = NULL;
    struct Sparse *pLastSparseNode = NULL;

    struct Node *pLastNode = NULL;

    for(int i = 1; i <= totalNumbers; i++)
    {
        int value, column, row;

        printf("%d - Enter row, value and column: ", i);
        scanf("%d %d %d", &row, &value, &column);

        struct Node *pCurrentNode = (struct Node *) malloc(sizeof(struct Node));
        pCurrentNode->pNext = NULL;
        pCurrentNode->value = value;
        pCurrentNode->column = column;


        if(lastRow != row)
        {
            struct Sparse *pSparseNode = (struct Sparse *) malloc(sizeof(struct Sparse));
            if(row == 0) pHeadNode = pSparseNode;
            if(pLastSparseNode != NULL) pLastSparseNode->pNextSparseNode = pSparseNode;
            pSparseNode->row = row;
            pSparseNode->column = columns;
            pSparseNode->pNextSparseNode = NULL;
            pSparseNode->pNode = pCurrentNode;
            pLastSparseNode = pSparseNode;
        }
        else
        {
            if(pLastNode != NULL)
            {
                pLastNode->pNext = pCurrentNode;
            }
        }
        lastRow = row;
        pLastNode = pCurrentNode;
    }

    return pHeadNode;
}

void display(struct Sparse *pSparse)
{
    while(pSparse != NULL)
    {
        struct Node *pCurrentNode = pSparse->pNode;
        for(int i = 0; i < pSparse->column; i++)
        {
            if(pCurrentNode->column == i)
            {
                printf(" %d",pCurrentNode->value);
                if(pCurrentNode->pNext != NULL) pCurrentNode = pCurrentNode->pNext;
            }
            else
            {
                printf(" 0");
            }
        }
        printf("\n");
        pSparse = pSparse->pNextSparseNode;
    }
}

int main()
{

    struct Sparse *pSparse = createSparse();

    display(pSparse);
    return 0;
}
