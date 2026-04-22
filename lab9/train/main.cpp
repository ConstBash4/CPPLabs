#include <iostream>
#include <string.h>
#include <conio.h>
using namespace std;

template <class T>
class Tstack
{
protected:
    int numItem;
    T *item;

public:
    Tstack(size_t size = 10)
    {
        numItem = 0;
        item = new T[size];
    }

    ~Tstack()
    {
        delete[] item;
    }

    void push(T t)
    {
        item[numItem++] = t;
    }

    T pop()
    {
        return item[--numItem];
    }

    bool empty()
    {
        return numItem == 0;
    }
};

int main()
{
    const int n = 3;
    int input[n] = {1, 5, 3};

    Tstack<int> st(n);
    int output[n];
    int k = 0;

    cout << "Input: ";
    for (int i = 0; i < n; i++)
        cout << input[i] << " ";
    cout << endl;

    for (int i = 0; i < n; i++)
    {
        int cur = input[i];

        while (!st.empty())
        {
            int t = st.pop(); // смотрим верх стека
            if (t > cur)
            {
                output[k++] = t; // выталкиваем
            }
            else
            {
                st.push(t); // возвращаем назад
                break;
            }
        }

        st.push(cur);
    }

    while (!st.empty())
    {
        output[k++] = st.pop();
    }

    cout << "Output: ";
    for (int i = 0; i < n; i++)
        cout << output[i] << " ";
    cout << endl;
    _getch();
    return 0;
}
