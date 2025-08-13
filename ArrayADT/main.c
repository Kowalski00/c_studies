#include <stdio.h>
#include <stdlib.h>

typedef struct Array{
	int *pA;
	int size;
    int length;
} Array;

void swap(int *psource, int *ptarget)
{
	int assist = *ptarget;
	*ptarget = *psource;
	*psource = assist;
}

int linearSearch(struct Array *parr, int key)
{
	int i;
	for( i = 0; i<parr->length; i++)
	{
		if(key == parr->pA[i])
		{
			//swap(&parr->pA[i], &parr->pA[i-1]);
			return i;
		}

	}
	return -1;

}

void display(struct Array *pArray)
{
	printf("\n");
	for(int i = 0; i < pArray->length; i++)
	{
		printf(" %d", pArray->pA[i]);
	}
}

void displayFull(struct Array *pArray)
{
	printf("\n");
	for(int i = 0; i < pArray->size; i++)
	{
		printf(" %d", pArray->pA[i]);
	}
}

int max(struct Array *pArray)
{
	int max = pArray->pA[0];
	for(int i = 1; i < pArray->length; i++)
	{
		if(pArray->pA[i] > max) max = pArray->pA[i];
	}

	return max;
}

int min(struct Array *pArray)
{
	int min = pArray->pA[0];
	for(int i = 1; i < pArray->length; i++)
	{
		if(pArray->pA[i] < min) min = pArray->pA[i];
	}

	return min;
}

int sum(struct Array *pArray)
{
	int total = 0;
	for(int i = 0; i < pArray->length; i++)
	{
		total += pArray->pA[i];
	}
	return total;
}

float avg(struct Array *pArray)
{
	return (float) (sum(pArray) / pArray->length);
}

int get(int index, struct Array *pArray)
{
	if(index >= 0 && index < pArray->size) return pArray->pA[index];

	return -1;
}

void set(int value, int index, struct Array *pArray)
{
	if(index >= 0 && index < pArray->size) pArray->pA[index] = value;
}

void reverse(struct Array *pArray)
{
	int *pAssist = (int *)malloc(pArray->length*sizeof(int));
	for(int i = pArray->length - 1, j = 0; i >= 0; i--, j++)
	{
		pAssist[j] = pArray->pA[i];
	}

	for(int i = 0; i < pArray->length; i++)
	{
		pArray->pA[i] = pAssist[i];
	}
}

void reverse2(struct Array *pArray)
{
	int assist;
	for(int i = 0, j = pArray->length - 1; i < j; i++, j--)
	{
		assist = pArray->pA[i];
		pArray->pA[i] = pArray->pA[j];
		pArray->pA[j] = assist;
	}
}

void lShift(struct Array *pArray)
{
	int assist = pArray->pA[0];
	for(int i = 1; i < pArray->length; i++)
	{
		pArray->pA[i-1] = pArray->pA[i];
	}
	pArray->pA[pArray->length - 1] = assist;
}

void rShift(struct Array *pArray)
{
	int assist = pArray->pA[pArray->length - 1];
	for(int i = pArray->length; i > 0; i--)
	{
		pArray->pA[i] = pArray->pA[i-1];
	}
	pArray->pA[0] = assist;
}

void insert(int value, struct Array *pArray)
{
	int i;
	for(i = pArray->length - 1; i > 0; i--)
	{
		pArray->pA[i + 1] = pArray->pA[i];
		if(value < pArray->pA[i]) break;
	}
	pArray->pA[i] = value;
	pArray->length = pArray->length + 1;
}

void insertAtIndex(int value, int index, struct Array *pArray)
{
	int i;
	for(i = pArray->length - 1; i >= index; i--)
	{
		pArray->pA[i + 1] = pArray->pA[i];
	}
	pArray->pA[index] = value;
	pArray->length = pArray->length + 1;
}

int isSorted(struct Array *pArray)
{
	for(int i = 0; i < pArray->length - 1; i++)
	{
		if(pArray->pA[i] > pArray->pA[i+1]) return 0;
	}

	return 1;
}

void rearrange(struct Array *pArray)
{
	int i = 0, j = pArray->length;
	while(i<j)
	{
		while(pArray->pA[i] < 0) i++;
		while(pArray->pA[i] >= 0) j--;

		if(i<j) swap(&pArray->pA[i], &pArray->pA[j]);
	}
}

void merge(struct Array *pArray1, struct Array *pArray2, struct Array *pResult)
{
	int i = 0, j = 0, k = 0;
	pResult->size = 10;
	pResult->pA = (int *)malloc(pResult->size*sizeof(int));
	pResult->length = pArray1->length + pArray2->length;

	while( i < pArray1->length && j<pArray2->length)
	{
		if(pArray1->pA[i] < pArray2->pA[j]) pResult->pA[k++] = pArray1->pA[i++];
		else pResult->pA[k++] = pArray2->pA[j++];
	}

	for(; i< pArray1->length; i++)
	{
		pResult->pA[k++] = pArray1->pA[i];
	}
	for(; j< pArray2->length; j++)
	{
		pResult->pA[k++] = pArray2->pA[j];
	}
}

void unionArray(struct Array *pArray1, struct Array *pArray2, struct Array *pResult)
{
	int i = 0, j = 0, k = 0;
	pResult->size = 10;
	pResult->pA = (int *)malloc(pResult->size*sizeof(int));

	while( i < pArray1->length && j<pArray2->length)
	{
		if(pArray1->pA[i] < pArray2->pA[j]) pResult->pA[k++] = pArray1->pA[i++];
		else if(pArray1->pA[i] > pArray2->pA[j]) pResult->pA[k++] = pArray2->pA[j++];
		else {
			pResult->pA[k++] = pArray1->pA[i++];
			j++;
		}
	}

	for(; i< pArray1->length; i++)
	{
		pResult->pA[k++] = pArray1->pA[i];
	}
	for(; j< pArray2->length; j++)
	{
		pResult->pA[k++] = pArray2->pA[j];
	}
	pResult->length = k;
}

void intersect(struct Array *pArray1, struct Array *pArray2, struct Array *pResult)
{
	int i = 0, j = 0, k = 0;
	pResult->size = 10;
	pResult->pA = (int *)malloc(pResult->size*sizeof(int));

	while( i < pArray1->length && j<pArray2->length)
	{
		if(pArray1->pA[i] < pArray2->pA[j])
			i++;
		else if(pArray1->pA[i] > pArray2->pA[j])
			j++;
		else if(pArray1->pA[i] == pArray2->pA[j])
		{
			pResult->pA[k++] = pArray1->pA[i++];
			j++;
		}
	}

	pResult->length = k;
}

void difference(struct Array *pArray1, struct Array *pArray2, struct Array *pResult)
{
	int i = 0, j = 0, k = 0;
	pResult->size = 10;
	pResult->pA = (int *)malloc(pResult->size*sizeof(int));

	while( i < pArray1->length && j<pArray2->length)
	{
		if(pArray1->pA[i] < pArray2->pA[j])
			pResult->pA[k++] = pArray1->pA[i++];
		else if(pArray1->pA[i] > pArray2->pA[j])
			j++;
		else
		{
			i++;
			j++;
		}
	}

	for(; i< pArray1->length; i++)
	{
		pResult->pA[k++] = pArray1->pA[i];
	}
	pResult->length = k;
}

void tests()
{
	struct Array arr;
	arr.size = 10;
	arr.pA = (int *)malloc(arr.size*sizeof(int));
	arr.length = 5;

	for(int i = 0; i<arr.size; i++)
	{
		arr.pA[i] = 0;
	}

	for(int i = 0; i<arr.length; i++)
	{
		arr.pA[i] = i+1;
	}


    displayFull(&arr);
	display(&arr);

	printf("\n isSorted: %d", isSorted(&arr));

	set(9,2,&arr);
	display(&arr);
	printf("\n isSorted: %d", isSorted(&arr));

	printf("\n linearSearch for 4: %d", linearSearch(&arr,4));
	printf("\n sum: %d", sum(&arr));
	printf("\n max: %d", max(&arr));
	printf("\n min: %d", min(&arr));
	printf("\n avg: %f", avg(&arr));

	reverse(&arr);
	display(&arr);

	reverse2(&arr);
	display(&arr);

	lShift(&arr);
	display(&arr);

	rShift(&arr);
	display(&arr);

	insert(7,&arr);
	display(&arr);

	insertAtIndex(8,5,&arr);
	display(&arr);

	struct Array arr1;
	arr1.size = 10;
	arr1.pA = (int *)malloc(arr.size*sizeof(int));
	arr1.length = 5;

	struct Array arr2;
	arr2.size = 10;
	arr2.pA = (int *)malloc(arr.size*sizeof(int));
	arr2.length = 5;

	int p = 0;
	for(int i = 0; i < 5; i++)
	{
		arr1.pA[i] = p += 2;
	}
    p = 0;
	for(int i = 0; i < 5; i++)
	{
		arr2.pA[i] = p += 3;
	}

	struct Array arr3;

	printf("\n merging : ");
	display(&arr1);
	display(&arr2);
	merge(&arr1,&arr2,&arr3);
	display(&arr3);

	printf("\n union : ");
	display(&arr1);
	display(&arr2);
	unionArray(&arr1,&arr2,&arr3);
	display(&arr3);

	printf("\n intersect : ");
	display(&arr1);
	display(&arr2);
	intersect(&arr1,&arr2,&arr3);
	display(&arr3);

	printf("\n difference : ");
	display(&arr1);
	display(&arr2);
	difference(&arr1,&arr2,&arr3);
	display(&arr3);
}

void findSingleMissing(struct Array *pAr)
{

	int sum = 0;
	for(int i = 0; i < pAr->length; i++)
	{
		sum += pAr->pA[i];	
	}

	int lastValue = pAr->pA[pAr->length - 1];
	int total = (lastValue*(lastValue + 1)) / 2;

	printf("\n missing value: %d", total - sum);
}

void findSingleMissing2(struct Array *pAr)
{

	int diff = pAr->pA[0];
	for(int i = 0; i < pAr->length; i++)
	{
		if(pAr->pA[i] - i != diff)
		{
			printf("\n missing value: %d", diff + i);
			break;
		}
	}
}

int sumElements(int[] array) {
	int sum = 0;
	for(int i = 0; i < array.length; i++) {
		sum += array[i];
	}
	return sum;
}

int main(int argc, char *argv[])
{

	struct Array arr;
	arr.size = 10;
	arr.pA = (int *)malloc(arr.size*sizeof(int));
	arr.length = 10;

	for(int i = 1; i<=arr.size; i++)
	{
		if( i >= 6)
			arr.pA[i-1] = i + 1;
		else
			arr.pA[i-1] = i;
	}

	display(&arr);
	findSingleMissing(&arr);
	findSingleMissing2(&arr);

	return 0;
}
