//geometry.h

typedef struct
{
    int real;
    int imag;
} Complex;

float magnitude(Complex c);
float phase(Complex c);


//geometry.c

#include<stdio.h>
#include<math.h>
#include "geometry.h"

float magnitude(Complex c)
{
    return sqrt((c.real * c.real) + (c.imag * c.imag));
}

float phase(Complex c)
{
    return atan2(c.imag, c.real);
}


//main.c

#include<stdio.h>
#include "geometry.h"

int main()
{
    Complex c;

    printf("Enter real and imaginary part: ");
    scanf("%d%d", &c.real, &c.imag);

    printf("Magnitude = %.2f\n", magnitude(c));

    printf("Phase Angle = %.2f\n", phase(c));

    return 0;
}


# STATIC LIBRARY

gcc -c geometry.c

ar rcs libgeometry.a geometry.o

gcc main.c -L. -lgeometry -o static -lm

./static


# DYNAMIC LIBRARY

gcc -shared -fPIC geometry.c -o libgeometry.so

gcc main.c -L. -lgeometry -o dynamic -lm

export LD_LIBRARY_PATH=.

./dynamic