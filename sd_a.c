//complex.h

typedef struct
{
    int real;
    int imag;
} Complex;

Complex add_complex(Complex a, Complex b);
Complex mul_complex(Complex a, Complex b);


//complex.c

#include "complex.h"

Complex add_complex(Complex a, Complex b)
{
    Complex c;

    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;

    return c;
}

Complex mul_complex(Complex a, Complex b)
{
    Complex c;

    c.real = (a.real * b.real) - (a.imag * b.imag);
    c.imag = (a.real * b.imag) + (a.imag * b.real);

    return c;
}


//test.c

#include<stdio.h>
#include "complex.h"

int main()
{
    Complex a, b, sum, mul;

    printf("Enter real and imaginary part of first complex number: ");
    scanf("%d%d", &a.real, &a.imag);

    printf("Enter real and imaginary part of second complex number: ");
    scanf("%d%d", &b.real, &b.imag);

    sum = add_complex(a, b);
    mul = mul_complex(a, b);

    printf("Addition = %d + %di\n", sum.real, sum.imag);

    printf("Multiplication = %d + %di\n", mul.real, mul.imag);

    return 0;
}


# STATIC LINKING

gcc -c complex.c

ar rcs libcomplex.a complex.o

gcc test.c -L. -lcomplex -o test

./test


# DYNAMIC LINKING

gcc -shared -fPIC complex.c -o libcomplex.so

gcc test.c -L. -lcomplex -o dynamic

export LD_LIBRARY_PATH=.

./dynamic