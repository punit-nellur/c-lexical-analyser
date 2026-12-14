#include <stdio.h>

#define MAX 100

int main()
{
    // Keywords
    int a = 10;
    float b = 12.56;
    char ch = 'A';

    // Identifiers
    int student123 = 100;
    int _count = 20;
    int total_value = 50;

    // Operators
    a = a + 10;
    a++;
    a += 5;
    a--;
    a *= 2;
    a /= 2;

    if (a >= 10 && b != 0)
    {
        printf("Hello World");
    }

    // Special characters
    int arr[5] = {1, 2, 3, 4, 5};

    // Constants
    int x = 12345;
    float y = 0.5;

    // String literals
    char str[] = "Lexical Analyzer";
    char msg[] = "Testing 123";

    // Character constants
    char c1 = 'X';
    char c2 = '5';

    return 0;
}
