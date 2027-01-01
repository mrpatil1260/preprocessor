#include<stdio.h>
// Simple macro
#define PI 3.14
#define NUM 10

// Function-like macros
#define SQUARE(x) ((x) * (x))
#define ADD(a,b) ((a) + (b))

int main()
{
    // Single-line comment test

    /*
       Multi-line comment test
    */

    int a = NUM;
    int b = 20;

    float pi = PI;

    int square = SQUARE(5);
    int sum = ADD(10, 20);

    // String test (macro should not be replaced inside it)
    printf("NUM and PI should remain unchanged\n");

    printf("a = %d\n", a);
    printf("b = %d\n", b);
    printf("PI = %.2f\n", pi);
    printf("Square = %d\n", square);
    printf("Sum = %d\n", sum);

    return 0;
}

