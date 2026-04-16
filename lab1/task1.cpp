#include <iostream>
using namespace std;

double power(double x, int n)
{
    if (n == 0)
        return 1.0;
    if (n < 0)
        return 1.0 / power(x, -n);

    double result = 1.0;
    for (int i = 0; i < n; ++i)
    {
        result *= x;
    }
    return result;
}

int main(void)
{
    int i;
    double k;
    for (i = -10; i < 10; i++)
    {
        k = power(2.5, i);
        cout << "i = " << i << ", k = " << k << endl;
    }
    return 0;
}