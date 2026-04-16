#include <iostream>
using namespace std;

void obmen1(int x, int y)
{
    int temp = x;
    x = y;
    y = temp;
    cout << "inside obmen1: x = " << x << ", y = " << y << endl;
}

void obmen2(int *x, int *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}

void obmen3(int &x, int &y)
{
    int temp = x;
    x = y;
    y = temp;
}

int main(void)
{
    int a = 2, b = 5;
    cout << "before obmen: a = " << a << " b = " << b << endl;
    obmen1(a, b);
    cout << "after obmen1: a = " << a << " b = " << b << endl;
    obmen2(&a, &b);
    cout << "after obmen2: a = " << a << " b = " << b << endl;
    obmen3(a, b);
    cout << "after obmen3: a = " << a << " b = " << b << endl;

    return 0;
}