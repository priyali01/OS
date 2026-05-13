//lib1.h
int factorial(int n);
int isPrime(int n);

//lib1.c
#include "lib1.h"

int factorial(int n)
{
    if(n <= 1)
        return 1;

    return n * factorial(n - 1);
}

int isPrime(int n)
{
    int i;

    if(n <= 1)
        return 0;

    for(i = 2; i <= n / 2; i++)
    {
        if(n % i == 0)
            return 0;
    }

    return 1;
}

//lib2.h
int isEven(int n);
int square(int n);

//lib2.c
#include "lib2.h"

int isEven(int n)
{
    if(n % 2 == 0)
        return 1;

    return 0;
}

int square(int n)
{
    return n * n;
}

//driver.c
#include<stdio.h>
#include "lib1.h"
#include "lib2.h"

int main()
{
    int n;

    printf("Enter a number: ");
    scanf("%d", &n);

    printf("Factorial = %d\n", factorial(n));

    if(isPrime(n))
        printf("Prime Number\n");
    else
        printf("Not Prime\n");

    if(isEven(n))
        printf("Even Number\n");
    else
        printf("Odd Number\n");

    printf("Square = %d\n", square(n));

    return 0;
}

# STATIC LINKING

gcc -c lib1.c
gcc -c lib2.c

ar rcs libmylib.a lib1.o lib2.o

gcc driver.c -L. -lmylib -o static

./static

# DYNAMIC LINKING

gcc -shared -fPIC lib1.c lib2.c -o libmylib.so

gcc driver.c -L. -lmylib -o dynamic

export LD_LIBRARY_PATH=.

./dynamic
 