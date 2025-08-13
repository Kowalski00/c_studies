#include <stdio.h>
#include <stdlib.h>

typedef struct Term
{
    int coef;
    int exp;
} Term;

typedef struct Poly
{
    int size;
    struct Term *pT;
} Poly;

void create(struct Poly *p)
{
    printf("Enter size:\n");
    scanf("%d", &p->size);
    p->pT = (struct Term *) malloc(p->size * sizeof(struct Term));

    printf("\nEnter terms\n");
    for(int i = 0; i < p->size; i++)
    {
        scanf("%d %d",&p->pT[i].coef, &p->pT[i].exp);
    }
}

void display(struct Poly *p)
{
    int i;
    for(i = 0; i < p->size; i++)
    {
        printf("%dx%d+", p->pT[i].coef, p->pT[i].exp);
    }

}

struct Poly * add(struct Poly *p1, struct Poly *p2)
{
    struct Poly *sum;
    sum = (struct Poly *) malloc(sizeof(struct Poly));
    sum->pT = (struct Term *) malloc((p1->size + p2->size) * sizeof(struct Term));

    int i = 0, j = 0, k = 0;
    while( i < p1->size && j < p2->size)
    {
        if(p1->pT[i].exp > p2->pT[j].exp)
        {
            sum->pT[k++] = p1->pT[i++];
        }
        else if(p1->pT[i].exp < p2->pT[j].exp)
        {
            sum->pT[k++] = p2->pT[j++];
        }
        else
        {
            sum->pT[k].exp = p1->pT[i].exp;
            sum->pT[k++].coef = p1->pT[i++].coef + p2->pT[j++].coef;
        }
    }
    for(;i < p1->size; i++) sum->pT[k++] = p1->pT[i];
    for(;j < p2->size; j++) sum->pT[k++] = p2->pT[j];

    sum->size = k;

    return sum;
}

int main()
{
    struct Poly p, p2, *p3;

    create(&p);
    display(&p);

    create(&p2);
    display(&p2);

    p3 = add(&p,&p2);

    printf("\n\n result: \n");
    display(p3);

    return 0;
}
