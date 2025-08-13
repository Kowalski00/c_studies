#include <stdio.h>
#include <stdlib.h>

void printLength(char string[])
{
    int i;
    for(i = 0;string[i] != '\0'; i++) {}
    printf("\n Length is: %d", i);
}

char toLowerCase(char string[])
{
    int i;
    for(i = 0; string[i] != '\0'; i++)
    {
        if(string[i] >= 65 && string[i] <= 90)
        {
            string[i] += 32;
        }
    }
    return string;
}

char toUpperCase(char string[])
{
    int i;
    for(i = 0; string[i] != '\0'; i++)
    {
        if(string[i] >= 97 && string[i] <= 122)
        {
            string[i] -= 32;
        }
    }

    return string;
}

void countChars(char s[])
{
    int i = 0, vowelCounter = 0, cnstCounter = 0, wordsCounter = 1;

    for(i = 0; s[i] != '\0'; i++)
    {
        if(s[i] == 'a' || s[i] == 'A' || s[i] == 'e' || s[i] == 'E' || s[i] == 'i' || s[i] == 'I' || s[i] == 'o' || s[i] == 'O' || s[i] == 'u' || s[i] == 'U')
        {
            vowelCounter++;
        }
        else if(( s[i] >= 65 && s[i] <= 90 ) || ( s[i] >= 97 && s[i] <= 122 ))
        {
            cnstCounter++;
        }

        if( s[i] == ' ' && s[i-1] != ' ') wordsCounter ++;
    }

    printf("\n vowels: %d", vowelCounter);
    printf("\n consonants: %d", cnstCounter);
    printf("\n words: %d", wordsCounter);
}

void isValid(char s[])
{
    int i;
    int isValid = 1;
    for(i = 0; s[i] != '\0'; i++)
    {
        if( (s[i] <= 65 || s[i] >= 90) && (s[i] <= 97 || s[i] >= 122) && (s[i] <= 48 || s[i] >= 57)) isValid = 0;
    }

    printf("\n isValid: %d",isValid);
}

void reverse(char s[])
{
    int i, j;
    for(i = 0; s[i] != '\0'; i++){}
    i = i-1;

    char reversed[i];

    for(j = 0; i >= 0; j++, i--)
    {
        reversed[j] = s[i];
    }
    reversed[j] = '\0';

    printf("\n\n %s",reversed);
}

static int factorial(int number) {

    int result = 1;

    for(; number > 0; number--) {
        result *= number;
    }

    return result;
}

void compare(char A[], char B[])
{
    int i = 0, j = 0;
    for(i = 0, j = 0; A[i] != '\0' && B[j] != '\0'; i++, j++)
    {
        if( A[i] != B[j]) break;
    }

    printf("\n\n");
    if( A[i] == B[j] ) printf("Equal strings");
    else if( A[i] < B[j]) printf("First string is shorter");
    else printf("Second string is longer");
}

void isPalindrome(char a[])
{
    int i = 0, j = 0, isValid = 1;
    for(i; a[i] != '\0'; i++){}
    i--;

    for(i, j; a[j] != '\0'; j++, i--)
    {
        if(a[i] != a[j])
        {
            isValid = 0;
        }
    }

    printf("\n Is palindrome: %d", isValid);
}

void findDuplicates(char a[])
{
    int i = 0;
    for(i; a[i] != '\0'; i++){}
    i--;

    int bitset[150];
    for(int j = 0; j < 150; j++)
    {
        bitset[j] = 0;
    }

    for(int k = 0; a[k] != '\0'; k++)
    {
        bitset[a[k]]++;
    }

    for(int j = 0; j < 150; j++)
    {
        if(bitset[j] > 1) {
            printf("\n duplicate char: %c", j);
            printf("\n duplicate qtty: %d", bitset[j]);
        }
    }
}

void findDuplicates2(char a[])
{
    long int L = 0, x = 0;
    int i = 0;
    for(i; a[i] != '\0'; i++)
    {
        x = 1;
        x = x << (a[i] - 97);

        if((x & L) > 0)
        {
            printf("\n\n duplicate char: %c", a[i]);
        }
        else
        {
            L = x | L;
        }
    }
}

void isAnagram(char a[], char b[])
{
    int lengthA = 0, lengthB = 0;
    for(lengthA; a[lengthA] != '\0'; lengthA++){}
    lengthA--;
    for(lengthB; b[lengthB] != '\0'; lengthB++){}
    lengthB--;

    if( lengthA != lengthB )
    {
        printf("\n\n Not Anagram");
        return;
    }

    int bitset[lengthA];
    for(int k = 0; k < lengthA ; k++)
    {
        bitset[k] = 0;
    }
    int i;
    for(i = 0; a[i] != '\0'; i++)
    {
        bitset[a[i] - 97] += 1;
    }

    int y;
    for(int y = 0; b[y] != '\0'; y++)
    {
        bitset[b[y] - 97] -= 1;
        if((bitset[b[y] - 97]) < 0)
        {
            printf("\n\n Not Anagram");
            return;
        }
    }

    printf("\n\n Anagram");
}

int permBitset[10] = {0};
int result[10] = {0};
void getPermutations(char a[], int k)
{
    int iPerm;
    if(a[k] == '\0')
    {
        result[k] = '\0';
        printf("\n %s", result);
    }
    else
    {
        for(iPerm = 0; a[iPerm] != '\0'; iPerm++)
        {
            if(permBitset[iPerm] == 0)
            {
               result[k] =  a[iPerm];
               permBitset[iPerm] = 1;
               getPermutations(a, k+1);
               permBitset[iPerm] = 0;
            }
        }
    }
}

void perm(char a[], int l, int h)
{
    int i;

    if(l == h)
    {
        printf("\n %s",a);
    }
    else
    {
        for(i = l; i<=h; i++)
        {
            //swap(a[l], a[i]);
            //perm(s, l+1, h);
            //swap(a[l], a[i]);
        }
    }
}

int main()
{
    char A[10] = "WelCoMe";
    printf("\n %s", A);

    printLength(A);

    A[10] = toLowerCase(A);
    printf("\n %s", A);

    A[10] = toUpperCase(A);
    printf("\n %s", A);

    char B[20] = "How are you";
    printf("\n\n %s", B);
    countChars(B);

    char C[20] = "Ani?321";
    printf("\n\n %s", C);
    isValid(C);

    char D[10] = "welcome";
    reverse(D);

    char E[10] = "Painter";
    char F[10] = "Painting";
    compare(E,F);

    char G[10] = "madam";
    printf("\n\n %s", G);
    isPalindrome(G);
    char H[10] = "madim";
    printf("\n\n %s", H);
    isPalindrome(H);

    char I[10] = "madam";
    printf("\n\n %s", I);
    findDuplicates(I);

    char K[] = "finding";
    printf("\n\n %s", K);
    findDuplicates2(K);

    char L[] = "ABC";
    printf("\n\n %s", L);
    getPermutations(L, 0);

    return 0;
}
