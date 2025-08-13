#include <stdio.h>
#include <stdlib.h>

typedef struct Array{
	int *pA;
	int size;
    int length;
} Array;

int max(struct Array *pArray)
{
	int max = pArray->pA[0];
	for(int i = 1; i < pArray->length; i++)
	{
		if(pArray->pA[i] > max) max = pArray->pA[i];
	}

	return max;
}

void display(struct Array *pArray)
{
	printf("\n");
	for(int i = 0; i < pArray->length; i++)
	{
		printf(" %d", pArray->pA[i]);
	}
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

void findMultipleMissing(struct Array *pArr)
{
	int diff = pArr->pA[0];

	for(int i = 0; i < pArr->length; i++)
	{
		if(pArr->pA[i] - i != diff)
		{
			while(diff + i < pArr->pA[i])
			{
				printf("\n missing value: %d", diff + i);
				diff += 1;
			}
		}
	}

}

void findMultipleUnsorted(struct Array *pArr)
{
	int max = pArr->pA[0];
	for(int i = 0; i < pArr->length; i++)
	{
		if(pArr->pA[i] > max) max = pArr->pA[i];
	}

	int bitset[max];
	for(int i = 0; i < max; i++)
	{
		bitset[i] = 0;
	}
	for(int i = 0; i < pArr->length; i++)
	{
		bitset[pArr->pA[i]]++;
	}

	for(int i = 0; i < max; i++)
	{
		if(bitset[i] != 1) printf("\n missing value: %d",i);
	}
}

void findDuplicatesSorted(struct Array *pArr)
{
	int lastDuplicate = 0;
	for(int i = 0; i < pArr->length; i++)
	{
		if(pArr->pA[i] == pArr->pA[i+1] && pArr->pA[i] != lastDuplicate)
		{
			printf("\n duplicate: %d", pArr->pA[i]);
			lastDuplicate = pArr->pA[i];
		}
	}
}

void findDuplicatesSorted2(struct Array *pArr)
{
	int maxx = max(pArr);
	
	int bitset[maxx];
	for(int i = 0; i < maxx; i++)
	{
		bitset[i] = 0;
	}
	for(int i = 0; i < pArr->length; i++)
	{
		bitset[pArr->pA[i]]++;
	}
	
	for(int i = 0; i < maxx; i++)
	{
		if(bitset[i] > 1) printf("\n duplicate value: %d",i);
	}
}

void findPairWithSumK(struct Array *pArr, int k)
{

	int maxx = max(pArr);
	
	int bitset[maxx];
	for(int i = 0; i < maxx; i++)
	{
		bitset[i] = 0;
	}

	for(int i = 0; i < pArr->length; i++)
	{	
		int diff = 10 - pArr->pA[i];
		if(diff < 0) continue;
		if(bitset[diff] == 0)
		{
			bitset[pArr->pA[i]]++;
		}
		else
		{
			printf("\n pairs : %d, %d", diff, pArr->pA[i]);
		}
	}
}

void findPairWithSumOnSortedArray(struct Array *pArr, int k)
{

	int i = 0, j = pArr->length - 1;
	while(i < j)
	{
		if(pArr->pA[i] + pArr->pA[j] == k)
		{
			printf("\n pair : %d, %d", pArr->pA[i], pArr->pA[j]);
			i++;
			j--;
		}
		else if(pArr->pA[i] + pArr->pA[j] < k)
		{
			i++;
		}
		else
		{
			j--;
		}
	}	
}

void findMaxAndMin(struct Array *pArr)
{
	int min = pArr->pA[0], max = pArr->pA[0];
	for(int i = 1; i < pArr->length; i++)
	{
		if(pArr->pA[i] < min) min = pArr->pA[i];
		else if(pArr->pA[i] > max) max = pArr->pA[i];
	}
	printf("\n min: %d, max: %d",min, max);

}

int main()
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

	printf("\n\n missing single");
	display(&arr);
	findSingleMissing(&arr);
	findSingleMissing2(&arr);

	arr.pA[0] = 6;
	arr.pA[1] = 7;
	arr.pA[2] = 8;
	arr.pA[3] = 9;
	arr.pA[4] = 11;
	arr.pA[5] = 12;
	arr.pA[6] = 15;
	arr.pA[7] = 16;
	arr.pA[8] = 17;
	arr.pA[9] = 18;

	printf("\n\n missing multiple");
	display(&arr);
	findMultipleMissing(&arr);
	
	printf("\n\n missing multiple unsorted");
	display(&arr);
	findMultipleUnsorted(&arr);

	arr.pA[0] = 3;
	arr.pA[1] = 6;
	arr.pA[2] = 8;
	arr.pA[3] = 8;
	arr.pA[4] = 10;
	arr.pA[5] = 12;
	arr.pA[6] = 15;
	arr.pA[7] = 15;
	arr.pA[8] = 15;
	arr.pA[9] = 21;
	printf("\n\n find duplicate sorted");
	display(&arr);
	findDuplicatesSorted(&arr);
	findDuplicatesSorted2(&arr);

	arr.pA[0] = 6;
	arr.pA[1] = 3;
	arr.pA[2] = 8;
	arr.pA[3] = 10;
	arr.pA[4] = 16;
	arr.pA[5] = 7;
	arr.pA[6] = 5;
	arr.pA[7] = 2;
	arr.pA[8] = 9;
	arr.pA[9] = 14;
	printf("\n\n find pair with sum");
	display(&arr);
	findPairWithSumK(&arr, 10);
	
	printf("\n\n find min and max");
	display(&arr);
	findMaxAndMin(&arr);

    return 0;
}
