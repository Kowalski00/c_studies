#include <stdio.h>
#include <stdlib.h>

int foo(int n)
{
    if(n > 100)
        return n - 10;
    else
        return foo(foo(n+11));
}

int fibonacci(int n)
{
    if( n<=1 ) return n;

    return fibonacci(n-2) + fibonacci(n-1);
}

// Using memoization
int f[] = {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
int betterFibonacci(int n)
{
    if( n<=1 )
    {
        f[n] = n;
        return n;
    }
    else
    {
        if(f[n-2] == -1)
        {
            f[n-2] = betterFibonacci(n-2);
        }
        if(f[n-1] == -1)
        {
            f[n-1] = betterFibonacci(n-1);
        }
        f[n] = f[n-1] + f[n-2];
        return f[n];
    }
}

int combination(int n, int r)
{
    if(r == 0 || n == r) return 1;
    return combination(n - 1, r - 1) + combination(n - 1, r);
}

int main()
{
    int r = foo(95);
    printf(" %d",r);
    printf("\n%s","fib(5):");
    printf(" %d",fibonacci(5));
    printf("\n%s","betterFib(5):");
    printf(" %d",betterFibonacci(5));
    printf("\n%s","combination(4,2):");
    printf(" %d",combination(4,2));

    return 0;
}
