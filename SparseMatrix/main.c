#include <stdio.h>
#include <stdlib.h>

typedef struct Element
{
    int row;
    int column;
    int value;
} Element;

typedef struct Sparse
{
    int row;
    int column;
    int nze;
    struct Element *pE;
} Sparse;

void create(struct Sparse *s)
{
    printf("Enter dimensions:");
    scanf("%d %d", &s->row, &s->column);
    printf("Enter non zero elements:");
    scanf("%d", &s->nze);
    s->pE = (struct Element *)malloc(s->nze*sizeof(struct Element));

    printf("Enter all elements:");
    for(int i = 0; i < s->nze; i++)
    {
        printf("Element %d: ", i);
        scanf("%d %d %d", &s->pE[i].row, &s->pE[i].column, &s->pE[i].value);
    }
}

void display(struct Sparse *s)
{
    printf("\n Sparse: \n\n");

    int i, j, k = 0;

    for(i = 0; i < s->row; i++)
    {
        for(j = 0; j < s->column; j++)
        {
            if( i == s->pE[k].row && j == s->pE[k].column)
                printf("%d ", s->pE[k++].value);
            else
                printf("0 ");
        }
        printf("\n");
    }
}

struct Sparse * add(struct Sparse *s1, struct Sparse *s2)
{
    if(s1->row != s2->row || s1->column != s2->column) return 0;

    struct Sparse *sum;
    sum = (struct Sparse *)malloc(sizeof(struct Sparse));
    sum->row = s1->row;
    sum->column = s1->column;
    sum->pE = (struct Element *)malloc((s1->nze + s2->nze)*sizeof(struct Element));

    int i =0, j = 0, k = 0;

    while(i < s1->nze && j < s2->nze)
    {
        if(s1->pE[i].row < s2->pE[j].row)
        {
            sum->pE[k++] = s1->pE[i++];
        }
        else if(s1->pE[i].row > s2->pE[j].row)
        {
            sum->pE[k++] = s2->pE[j++];
        }
        else
        {
            if(s1->pE[i].column < s2->pE[j].column)
                sum->pE[k++] = s1->pE[i++];
            else if(s1->pE[i].column > s2->pE[j].column) 
                sum->pE[k++] = s2->pE[j++];
            else
            {
                sum->pE[k] = s1->pE[i];
                sum->pE[k++].value = s1->pE[i++].value + s2->pE[j++].value;
            }
        }
    }
    for(; i < s1->nze;i++) sum->pE[k++] = s1-> pE[i];
    for(; j < s2->nze;j++) sum->pE[k++] = s2-> pE[j];

    sum->nze = k;
    return sum;
}

int main()
{
    struct Sparse s;
    create(&s);
    display(&s);
    
    struct Sparse s2;
    create(&s2);
    display(&s2);

    struct Sparse *s3 = add(&s, &s2);
    display(s3);
    return 0;
}
