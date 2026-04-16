#define PR(x) printf("x=%u, *x=%d, &x=%u\n", x, *x, &x)
#include <stdio.h>
#include <iostream>
using namespace std;

int main()
{
    // Для int
    int intArray[] = {10, 20, 30};
    int *intPtr1 = intArray;
    int *intPtr2 = &intArray[2];

    cout << "int" << endl;
    PR(intPtr1);
    intPtr1++;
    PR(intPtr1);
    PR(intPtr2);
    intPtr2++;
    cout << "intPtr2 - intPtr1 = " << intPtr2 - intPtr1 << endl
         << endl;

    // Для float
    float floatArray[] = {1.1f, 2.2f, 3.3f};
    float *floatPtr1 = floatArray;
    float *floatPtr2 = &floatArray[2];

    cout << "float" << endl;
    PR(floatPtr1);
    floatPtr1++;
    PR(floatPtr1);
    PR(floatPtr2);
    floatPtr2++;
    cout << "floatPtr2 - floatPtr1 = " << floatPtr2 - floatPtr1 << endl
         << endl;

    // Для char
    char charArray[] = {'a', 'b', 'c'};
    char *charPtr1 = charArray;
    char *charPtr2 = &charArray[2];

    cout << "char" << endl;
    PR(charPtr1);
    charPtr1++;
    PR(charPtr1);
    PR(charPtr2);
    charPtr2++;
    cout << "charPtr2 - charPtr1 = " << charPtr2 - charPtr1 << endl
         << endl;

    // Для double
    double doubleArray[] = {1.1, 2.2, 3.3};
    double *doublePtr1 = doubleArray;
    double *doublePtr2 = &doubleArray[2];

    cout << "double" << endl;
    PR(doublePtr1);
    doublePtr1++;
    PR(doublePtr1);
    PR(doublePtr2);
    doublePtr2++;
    cout << "doublePtr2 - doublePtr1 = " << doublePtr2 - doublePtr1 << endl;

    return 0;
}