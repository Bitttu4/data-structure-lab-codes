#include <stdio.h>

// Function to demonstrate Call by Value
// The value of 'a' is a copy of the original variable.
// Changes to 'a' do not affect the original variable.
void callByValue(int a)
{
    printf("  [callByValue] Received a = %d (copy of x)\n", a);
    a = a + 10;
    printf("  [callByValue] Modified a = %d (only local copy changes)\n", a);
}

// Function to demonstrate Call by Reference
// The parameter 'b' is a pointer to the original variable.
// Changes to '*b' affect the original variable.
void callByReference(int *b)
{
    printf("  [callByReference] Received *b = %d (points to y)\n", *b);
    *b = *b + 10;
    printf("  [callByReference] Modified *b = %d (original y changes)\n", *b);
}

int main()
{
    int x = 5, y = 5;

    printf("Demonstrating Call by Value:\n");
    printf("Before callByValue, x = %d\n", x);
    callByValue(x);
    printf("After callByValue, x = %d (no change)\n\n", x);

    printf("Demonstrating Call by Reference:\n");
    printf("Before callByReference, y = %d\n", y);
    callByReference(&y);
    printf("After callByReference, y = %d (value changed)\n", y);

    return 0;
}