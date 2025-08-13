#include <stdio.h>
#include <stdlib.h>

typedef struct Matrix
{
    int *pA;
    int n;
} Matrix;

void setDiagonal(struct Matrix *pM, int line, int column, int value)
{
    if( line == column )
    {
        pM->pA[line - 1] = value;
    }
}

int getDiagonal(struct Matrix *pM, int line, int column)
{
    if(line == column)
    {
        return pM->pA[line-1];
    }

    return 0;
}

void displayDiagonal(struct Matrix *pM)
{
    printf("\n Diagonal Matrix: \n\n");
    int i,j;
    for(i = 0; i < pM->n; i++)
    {
        for(j = 0; j < pM->n; j++)
        {
            if(i==j)
            {
                printf(" %d", pM->pA[i]);
            }
            else
            {
                printf(" 0");
            }
        }
        printf("\n");
    }
}

int summation(int n)
{
    if(n <= 0) return 0;
    return n + summation(n-1);
}

int getIndex(int line, int column)
{
    if(column == 0) column = 1;
    return summation(line - 1) + column - 1;
}

void setLowerTriangularRowMajor(struct Matrix *pM, int value)
{
    int i, j, index;
    for(i = 0; i < pM->n; i++)
    {
        for(j = 0; j < pM->n; j++)
        {
            if(i >= j)
            {
                index = getIndex(i, j);
                pM->pA[index] = value;
            }
        }
    }
}

int getLowerTriangularRowMajor(struct Matrix *pM, int line, int column)
{
    if(line < column) return 0;
    int index = getIndex(line, column);
    return pM->pA[index];
}

void displayLowerTriangular(struct Matrix *pM)
{
    printf("\n Lower Triangular Matrix: \n\n");
    int i,j;
    for(i = 0; i < pM->n; i++)
    {
        for(j = 0; j < pM->n; j++)
        {
            if(i >= j)
            {
                int index = getIndex(i, j);
                printf(" %d", pM->pA[index]);
            }
            else
            {
                printf(" 0");
            }
        }
        printf("\n");
    }
}

int getIndexForUpper(int line, int column, int n)
{
    if(column == 0) column = 1;
    return ( ((line-1)*n) - ((line-2)*(line-1)/2) ) + (column-line);
}

void setUpperTriangularRowMajor(struct Matrix *pM, int value)
{
    int i, j, index;
    for(i = 0; i < pM->n; i++)
    {
        for(j = 0; j < pM->n; j++)
        {
            if(i <= j)
            {
                index = getIndexForUpper(i, j, pM->n);
                pM->pA[index] = value;
            }
        }
    }
}

void displayUpperTriangular(struct Matrix *pM)
{
    printf("\n Upper Triangular Matrix: \n\n");
    int i,j;
    for(i = 0; i < pM->n; i++)
    {
        for(j = 0; j < pM->n; j++)
        {
            if(i <= j)
            {
                int index = getIndexForUpper(i, j, pM->n);
                printf(" %d", pM->pA[index]);
            }
            else
            {
                printf(" 0");
            }
        }
        printf("\n");
    }
}

void setSymmetrical(struct Matrix *pM, int value, int line, int column)
{
    int index = ( ( (line * (line-1)) /2 ) + (column - 1));
    pM->pA[index] = value;
}

void displaySymmetrical(struct Matrix *pM)
{
    printf("\n Symmetrical Matrix: \n\n");
    int i,j;
    for(i = 1; i <= pM->n; i++)
    {
        for(j = 1; j <= pM->n; j++)
        {
            if(i >= j)
            {
                int index = ( ( (i * (i-1)) /2 ) + (j - 1));
                printf(" %d", pM->pA[index]);
            }
            else
            {
                int index = ( ( (j * (j-1)) /2 ) + (i - 1));
                printf(" %d", pM->pA[index]);
            }
        }
        printf("\n");
    }
}

void setTri(struct Matrix *pM, int lowerValue, int midValue, int higherValue)
{
    int index;
    for(int i = 1; i <= pM->n; i++)
    {
        for(int j = 1; j <= pM->n; j++)
        {
            if(i-j == 1)
            {
                index = i - 1;
                pM->pA[index] = lowerValue;
            }
            if(i-j == 0)
            {
                index = pM->n - 1 + i -1;
                pM->pA[index] = midValue;
            }
            if(i-j == -1)
            {
                index = 2 * (pM->n) - 1 ;
                pM->pA[index] = higherValue;
            }
        }
    }
}

void displayTri(struct Matrix *pM)
{
    printf("\n Tri Matrix: \n\n");
    int index;
    for(int i = 1; i <= pM->n; i++)
    {
        for(int j = 1; j <= pM->n; j++)
        {
            if(i-j == 1)
            {
                index = i - 1;
            }
            else if(i-j == 0)
            {
                index = pM->n - 1 + i -1;
            }
            else if(i-j == -1)
            {
                index = 2 * (pM->n) - 1 ;
            }
            else
            {
                printf(" 0");
                continue;
            }

            printf(" %d", pM->pA[index]);
        }
        printf("\n");
    }
}

void setToeplitz(struct Matrix *pM, int lowerValue, int higherValue)
{
    int index;
    for(int i = 1; i <= pM->n; i++)
    {
        for(int j = 1; j <= pM->n; j++)
        {
            if(i <= j && i == 1)
            {
                index = j-i;
                pM->pA[index] = lowerValue;
                lowerValue++;
            }
            if( i > j && j == 1)
            {
                index = pM->n + i - j - 1;
                pM->pA[index] = higherValue;
                higherValue++;
            }
        }
    }
}

void displayToeplitz(struct Matrix *pM)
{
    printf("\n Toeplitz Matrix: \n\n");
    int index;
    for(int i = 1; i <= pM->n; i++)
    {
        for(int j = 1; j <= pM->n; j++)
        {
            if(i <= j)
            {
                index = j - i;
                printf(" %d", pM->pA[index]);
            }
            else
            {
                index = pM->n + i - j - 1;
                printf(" %d", pM->pA[index]);
            }
        }
        printf("\n");
    }
}

int main()
{
    struct Matrix dMatrix;
	dMatrix.pA = (int *)malloc(10*sizeof(int));
	dMatrix.n = 5;

    setDiagonal(&dMatrix, 1, 1, 5);
    setDiagonal(&dMatrix, 2, 2, 8);
    setDiagonal(&dMatrix, 3, 3, 6);
    setDiagonal(&dMatrix, 4, 4, 9);
    setDiagonal(&dMatrix, 5, 5, 3);

    //displayDiagonal(&dMatrix);

    struct Matrix ltMatrix;
	ltMatrix.n = 5;
	ltMatrix.pA = (int *)malloc( (ltMatrix.n*(ltMatrix.n-1))/2 *sizeof(int));

    //setLowerTriangularRowMajor(&ltMatrix, 1);
    //displayLowerTriangular(&ltMatrix);

    struct Matrix utMatrix;
	utMatrix.n = 5;
	utMatrix.pA = (int *)malloc( (utMatrix.n*(utMatrix.n-1))/2 *sizeof(int));

    //setUpperTriangularRowMajor(&utMatrix, 2);
    //displayUpperTriangular(&utMatrix);
    
    struct Matrix symMatrix;
	symMatrix.n = 4;
	symMatrix.pA = (int *)malloc( (symMatrix.n*(symMatrix.n-1))/2 *sizeof(int));
    
    //setSymmetrical(&symMatrix, 1, 1, 1);
    //setSymmetrical(&symMatrix, 1, 2, 1);
    //setSymmetrical(&symMatrix, 1, 3, 1);
    //setSymmetrical(&symMatrix, 1, 4, 1);
    //setSymmetrical(&symMatrix, 2, 2, 2);
    //setSymmetrical(&symMatrix, 2, 3, 2);
    //setSymmetrical(&symMatrix, 2, 4, 2);
    //setSymmetrical(&symMatrix, 3, 3, 3);
    //setSymmetrical(&symMatrix, 3, 4, 3);
    //setSymmetrical(&symMatrix, 4, 4, 4);
    //displaySymmetrical(&symMatrix);
        
    struct Matrix triMatrix;
	triMatrix.n = 5;
	triMatrix.pA = (int *)malloc( (3*(triMatrix.n-2)) *sizeof(int));
    setTri(&triMatrix, 2, 3, 4);
    displayTri(&triMatrix);
    
    struct Matrix toeMatrix;
	toeMatrix.n = 5;
	toeMatrix.pA = (int *)malloc( ((toeMatrix.n*2)-1) *sizeof(int));
    setToeplitz(&toeMatrix, 1, 6);
    displayToeplitz(&toeMatrix);

    return 0;
}
