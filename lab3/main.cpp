#include <iostream>
#include <conio.h>
using namespace std;

void outputMas(int *mas, int n)
{
    for (int i = 0; i < n; i++)
        cout << mas[i] << ' ';
    cout << endl;
}

int *makeCopyMas(const int *mas, int n)
{
    int *copy = new int[n];

    for (int i = 0; i < n; ++i)
    {
        copy[i] = mas[i];
    }

    return copy;
}

void minMaxSort(int *mas, int n)
{
    int imin, imax, i;
    imin = imax = i = 0;
    for (i = 0; i < n; i++)
    {
        imin = i;
        for (int j = i + 1; j < n; j++)
            if (mas[j] < mas[imin])
                imin = j;
        int t = mas[i];
        mas[i] = mas[imin];
        mas[imin] = t;
    }
}

void bubbleSort(int *mas, int n)
{
    bool swapped;
    int temp;

    for (int i = 0; i < n - 1; ++i)
    {
        swapped = false;
        for (int j = 0; j < n - 1 - i; ++j)
        {
            if (mas[j] > mas[j + 1])
            {
                temp = mas[j];
                mas[j] = mas[j + 1];
                mas[j + 1] = temp;

                swapped = true;
            }
        }
        // Если за итерацию не было перестановок, то массив уже отсортирован
        if (!swapped)
            break;
    }
}

void fastSort(int *mas, int n)
{
    if (n <= 1)
        return;

    int left = 0;
    int right = n - 1;

    int pivot = mas[right];
    int i = left - 1;

    for (int j = left; j <= right - 1; ++j)
    {
        if (mas[j] <= pivot)
        {
            ++i;
            int tmp = mas[i];
            mas[i] = mas[j];
            mas[j] = tmp;
        }
    }

    int tmp = mas[i + 1];
    mas[i + 1] = mas[right];
    mas[right] = tmp;
    int p = i + 1;

    fastSort(mas, p);
    fastSort(mas + p + 1, n - p - 1);
}

void sortAsc(int *mas, int N1, int N2)
{
    // Проверяем границы – не делаем ничего, если диапазон неверный
    if (N1 < 0 || N2 >= 0 && N1 > N2)
        return;

    // Считаем длину диапазона
    const int len = N2 - N1 + 1;
    if (len <= 1)
        return; // если длина равна 0 или 1, то сортировать нечего

    // Классическая пузырьковая сортировка
    for (int i = 0; i < len - 1; ++i)
    {
        for (int j = N1; j < N1 + len - 1 - i; ++j)
        {
            if (mas[j] > mas[j + 1])
            {
                int tmp = mas[j];
                mas[j] = mas[j + 1];
                mas[j + 1] = tmp;
            }
        }
    }
}

void sortDesc(int *mas, int N1, int N2)
{
    // Проверяем границы – не делаем ничего, если диапазон неверный
    if (N1 < 0 || N2 >= 0 && N1 > N2)
        return;

    const int len = N2 - N1 + 1;
    if (len <= 1)
        return; // если длина равна 0 или 1, то сортировать нечего

    // Классическая пузырьковая сортировка
    for (int i = 0; i < len - 1; ++i)
    {
        for (int j = N1; j < N1 + len - 1 - i; ++j)
        {
            if (mas[j] < mas[j + 1]) // «переставляем» наоборот
            {
                int tmp = mas[j];
                mas[j] = mas[j + 1];
                mas[j + 1] = tmp;
            }
        }
    }
}

void evenAscOddDesc(int *mas, int n)
{
    if (n <= 1)
        return;

    // Разделяем массив на чётные и нечётные элементы
    // временные буфера
    int *evens = new int[n];
    int *odds = new int[n];
    int cntEven = 0, cntOdd = 0;

    for (int i = 0; i < n; ++i)
    {
        if (mas[i] % 2 == 0)
        { // чётное
            evens[cntEven++] = mas[i];
        }
        else
        { // нечётное
            odds[cntOdd++] = mas[i];
        }
    }

    // Копируем обратно в оригинальный массив
    for (int i = 0; i < cntEven; ++i)
        mas[i] = evens[i];
    for (int i = 0; i < cntOdd; ++i)
        mas[cntEven + i] = odds[i];

    // Сортируем нужные интервалы
    sortAsc(mas, 0, cntEven - 1);  // чётные по возрастанию
    sortDesc(mas, cntEven, n - 1); // нечётные по убыванию

    // Освобождаем память
    delete[] evens;
    delete[] odds;
}

int main()
{
    const int mas[] = {2, 5, -8, 1, -4, 6, 3, -5, -9, 13, 0, 4, 9};
    int n = sizeof(mas) / sizeof(int);

    int *masCopy_MinMax = makeCopyMas(mas, n);
    int *masCopy_Bubble = makeCopyMas(mas, n);
    int *masCopy_Fast = makeCopyMas(mas, n);
    int *masCopy_Asc = makeCopyMas(mas, n);
    int *masCopy_Desc = makeCopyMas(mas, n);
    int *masCopy_EvenOdd = makeCopyMas(mas, n);

    cout << "Mas: ";
    outputMas(masCopy_MinMax, n);

    cout << "MinMax Sorted Mas: ";
    minMaxSort(masCopy_MinMax, n);
    outputMas(masCopy_MinMax, n);

    cout << "Bubble Sorted Mas: ";
    bubbleSort(masCopy_Bubble, n);
    outputMas(masCopy_Bubble, n);

    cout << "Fast Sorted Mas: ";
    fastSort(masCopy_Fast, n);
    outputMas(masCopy_Fast, n);

    int N1 = 3;
    int N2 = 8;
    cout << "Asc Sorted Mas between (" << N1 << " and " << N2 << "):";
    sortAsc(masCopy_Asc, N1, N2);
    outputMas(masCopy_Asc, n);

    cout << "Desc Sorted Mas between (" << N1 << " and " << N2 << "):";
    sortDesc(masCopy_Desc, N1, N2);
    outputMas(masCopy_Desc, n);

    cout << "Even and Odd Sorted Mas: ";
    evenAscOddDesc(masCopy_EvenOdd, n);
    outputMas(masCopy_EvenOdd, n);

    delete[] masCopy_MinMax;
    delete[] masCopy_Bubble;
    delete[] masCopy_Fast;
    delete[] masCopy_Asc;
    delete[] masCopy_Desc;
    delete[] masCopy_EvenOdd;
    return 0;
}
