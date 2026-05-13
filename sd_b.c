//math.h

typedef struct
{
    int real;
    int imag;
} Complex;

float absolute(Complex c);
Complex power_complex(Complex c);


//math.c

#include<stdio.h>
#include<math.h>
#include "math.h"

float absolute(Complex c)
{
    return sqrt((c.real * c.real) + (c.imag * c.imag));
}

Complex power_complex(Complex c)
{
    Complex p;

    p.real = (c.real * c.real) - (c.imag * c.imag);
    p.imag = 2 * c.real * c.imag;

    return p;
}


//test.c

#include<stdio.h>
#include "math.h"

int main()
{
    Complex c, p;
    float mag;

    printf("Enter real and imaginary part: ");
    scanf("%d%d", &c.real, &c.imag);

    mag = absolute(c);

    p = power_complex(c);

    printf("Magnitude = %.2f\n", mag);

    printf("Power = %d + %di\n", p.real, p.imag);

    return 0;
}


# Create shared library

gcc -fPIC -shared -o libmath.so math.c


# Compile test program

gcc test.c -L. -lmath -Wl,-rpath,. -o test -lm


# Run

./test