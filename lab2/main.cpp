#include <iostream>
#include <iomanip>
#include <stdlib.h>
#include <conio.h>
#define N 5
using namespace std;

// поиск минимального элемента матрицы
float findMin(float m[N][N])
{
    float minVal = m[0][0];
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (m[i][j] < minVal)
            {
                minVal = m[i][j];
            }
        }
    }
    return minVal;
}

// поиск максимального элемента матрицы
float findMax(float m[N][N])
{
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (m[i][j] > maxVal)
            {
                maxVal = m[i][j];
            }
        }
    }
    return maxVal;
}

// поиск максимума в нижнетреугольной части матрицы
float maxLowerTriangle(float m[N][N])
{
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j <= i; j++) // нижняя треугольная часть
        {
            if (m[i][j] > maxVal)
            {
                maxVal = m[i][j];
            }
        }
    }
    return maxVal;
}

// поиск минимума в нижнетреугольной части матрицы
float minLowerTriangle(float m[N][N])
{
    float minVal = m[0][0];
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j <= i; j++) // нижняя треугольная часть
        {
            if (m[i][j] < minVal)
            {
                minVal = m[i][j];
            }
        }
    }
    return minVal;
}

// поиск максимума в верхнетреугольной части матрицы
float maxUpperTriangle(float m[N][N])
{
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++)
    {
        for (int j = i; j < N; j++) // верхняя треугольная часть
        {
            if (m[i][j] > maxVal)
            {
                maxVal = m[i][j];
            }
        }
    }
    return maxVal;
}

// поиск минимума в верхнетреугольной части матрицы
float minUpperTriangle(float m[N][N])
{
    float minVal = m[0][0];
    for (int i = 0; i < N; i++)
    {
        for (int j = i; j < N; j++) // верхняя треугольная часть
        {
            if (m[i][j] < minVal)
            {
                minVal = m[i][j];
            }
        }
    }
    return minVal;
}

// поиск минимума на главной диагонали
float minMainDiagonal(float m[N][N])
{
    float minVal = m[0][0];
    for (int i = 0; i < N; i++)
    {
        if (m[i][i] < minVal)
        {
            minVal = m[i][i];
        }
    }
    return minVal;
}

// поиск максимума на главной диагонали
float maxMainDiagonal(float m[N][N])
{
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++)
    {
        if (m[i][i] > maxVal)
        {
            maxVal = m[i][i];
        }
    }
    return maxVal;
}

// поиск минимума на побочной диагонали
float minSecondaryDiagonal(float m[N][N])
{
    float minVal = m[0][N - 1];
    for (int i = 0; i < N; i++)
    {
        if (m[i][N - 1 - i] < minVal)
        {
            minVal = m[i][N - 1 - i];
        }
    }
    return minVal;
}

// поиск максимума на побочной диагонали
float maxSecondaryDiagonal(float m[N][N])
{
    float maxVal = m[0][N - 1];
    for (int i = 0; i < N; i++)
    {
        if (m[i][N - 1 - i] > maxVal)
        {
            maxVal = m[i][N - 1 - i];
        }
    }
    return maxVal;
}

// вычисление среднего арифметического нижнетреугольной части
float avgLowerTriangle(float m[N][N])
{
    float sum = 0.0;
    int count = 0;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j <= i; j++)
        {
            sum += m[i][j];
            count++;
        }
    }
    return (count > 0) ? (sum / count) : 0.0;
}

// вычисление среднего арифметического верхнетреугольной части
float avgUpperTriangle(float m[N][N])
{
    float sum = 0.0;
    int count = 0;
    for (int i = 0; i < N; i++)
    {
        for (int j = i; j < N; j++)
        {
            sum += m[i][j];
            count++;
        }
    }
    return (count > 0) ? (sum / count) : 0.0;
}

// вычисление суммы строк
void rowSums(float m[N][N], float sums[N])
{
    for (int i = 0; i < N; i++)
    {
        sums[i] = 0;
        for (int j = 0; j < N; j++)
        {
            sums[i] += m[i][j];
        }
    }
}

// вычисление суммы столбцов
void colSums(float m[N][N], float sums[N])
{
    for (int j = 0; j < N; j++)
    {
        sums[j] = 0;
        for (int i = 0; i < N; i++)
        {
            sums[j] += m[i][j];
        }
    }
}

// поиск минимума в строках
void rowMin(float m[N][N], float mins[N])
{
    for (int i = 0; i < N; i++)
    {
        mins[i] = m[i][0];
        for (int j = 1; j < N; j++)
        {
            if (m[i][j] < mins[i])
            {
                mins[i] = m[i][j];
            }
        }
    }
}

// поиск максимума в строках
void rowMax(float m[N][N], float maxs[N])
{
    for (int i = 0; i < N; i++)
    {
        maxs[i] = m[i][0];
        for (int j = 1; j < N; j++)
        {
            if (m[i][j] > maxs[i])
            {
                maxs[i] = m[i][j];
            }
        }
    }
}

// поиск минимума в столбцах
void colMin(float m[N][N], float mins[N])
{
    for (int j = 0; j < N; j++)
    {
        mins[j] = m[0][j];
        for (int i = 1; i < N; i++)
        {
            if (m[i][j] < mins[j])
            {
                mins[j] = m[i][j];
            }
        }
    }
}

// поиск максимума в столбцах
void colMax(float m[N][N], float maxs[N])
{
    for (int j = 0; j < N; j++)
    {
        maxs[j] = m[0][j];
        for (int i = 1; i < N; i++)
        {
            if (m[i][j] > maxs[j])
            {
                maxs[j] = m[i][j];
            }
        }
    }
}

// сумма нижнетреугольной части
float sumLowerTriangle(float m[N][N])
{
    float sum = 0.0;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j <= i; j++)
        {
            sum += m[i][j];
        }
    }
    return sum;
}

// сумма верхнетреугольной части
float sumUpperTriangle(float m[N][N])
{
    float sum = 0.0;
    for (int i = 0; i < N; i++)
    {
        for (int j = i; j < N; j++)
        {
            sum += m[i][j];
        }
    }
    return sum;
}

// среднее арифметическое элементов каждой строки
void rowAverages(float m[N][N], float averages[N])
{
    for (int i = 0; i < N; i++)
    {
        averages[i] = 0.0;
        for (int j = 0; j < N; j++)
        {
            averages[i] += m[i][j];
        }
        averages[i] /= N;
    }
}

// среднее арифметическое элементов каждого столбца
void colAverages(float m[N][N], float averages[N])
{
    for (int i = 0; i < N; i++)
    {
        averages[i] = 0.0;
        for (int j = 0; j < N; j++)
        {
            averages[i] += m[j][i];
        }
        averages[i] /= N;
    }
}

// среднее арифметическое элементов всей матрицы
float matrixAverage(float m[N][N])
{
    float total = 0.0;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            total += m[i][j];
        }
    }
    return total / (N * N);
}

// поиск элемента, максимально близкого к среднему арифметическому в матрице
void findClosestToAverage(float m[N][N], int &row, int &col, float &averageMatrix)
{
    averageMatrix = matrixAverage(m);

    float minDiff = abs(m[0][0] - averageMatrix);
    row = 0;
    col = 0;

    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < N; ++j)
        {
            float diff = abs(m[i][j] - averageMatrix);

            if (diff < minDiff)
            {
                minDiff = diff;
                row = i;
                col = j;
            }
        }
    }
}

int main()
{
    float m[N][N];
    int i, j;
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
            m[i][j] = rand() / 10.;
    }
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            cout << setw(8) << setprecision(5) << m[i][j];
        }
        cout << endl;
    }

    cout << "\nMinimum of the matrix: " << findMin(m) << endl;
    cout << "Maximum of the matrix: " << findMax(m) << endl;
    cout << "Minimum of lower triangle: " << minLowerTriangle(m) << endl;
    cout << "Maximum of lower triangle: " << maxLowerTriangle(m) << endl;
    cout << "Minimum of upper triangle: " << minUpperTriangle(m) << endl;
    cout << "Maximum of upper triangle: " << maxUpperTriangle(m) << endl;
    cout << "Minimum of main diagonal: " << minMainDiagonal(m) << endl;
    cout << "Maximum of main diagonal: " << maxMainDiagonal(m) << endl;
    cout << "Minimum of secondary diagonal: " << minSecondaryDiagonal(m) << endl;
    cout << "Maximum of secondary diagonal: " << maxSecondaryDiagonal(m) << endl;
    cout << "Average of lower triangle: " << avgLowerTriangle(m) << endl;
    cout << "Average of upper triangle: " << avgUpperTriangle(m) << endl;

    float rowSumsArr[N], colSumsArr[N];
    float rowMins[N], rowMaxs[N];
    float colMins[N], colMaxs[N];

    rowSums(m, rowSumsArr);
    colSums(m, colSumsArr);
    rowMin(m, rowMins);
    rowMax(m, rowMaxs);
    colMin(m, colMins);
    colMax(m, colMaxs);

    cout << "\nRow sums: ";
    for (i = 0; i < N; i++)
        cout << "Row " << i + 1 << ": " << rowSumsArr[i] << "  ";
    cout << "\nColumn sums: ";
    for (i = 0; i < N; i++)
        cout << "Column " << i + 1 << ": " << colSumsArr[i] << "  ";

    cout << "\n\nMinimum row values: ";
    for (i = 0; i < N; i++)
        cout << "Row " << i + 1 << ": " << rowMins[i] << "  ";
    cout << "\nMinimum column values: ";
    for (i = 0; i < N; i++)
        cout << "Column " << i + 1 << ": " << colMins[i] << "  ";

    cout << "\n\nMaximum row values: ";
    for (i = 0; i < N; i++)
        cout << "Row " << i + 1 << ": " << rowMaxs[i] << "  ";
    cout << "\nMaximum column values: ";
    for (i = 0; i < N; i++)
        cout << "Column " << i + 1 << ": " << colMaxs[i] << "  ";

    float rowAveragesArr[N], colAveragesArr[N];
    float sumLower = sumLowerTriangle(m);
    float sumUpper = sumUpperTriangle(m);
    int closestRow, closestCol;
    float averageMatrix;
    findClosestToAverage(m, closestRow, closestCol, averageMatrix);
    rowAverages(m, rowAveragesArr);
    colAverages(m, colAveragesArr);

    cout << "Average row values: ";
    for (int i = 0; i < N; i++)
    {
        cout << rowAveragesArr[i] << " ";
    }
    cout << "\n";

    cout << "Average column values: ";
    for (int i = 0; i < N; i++)
    {
        cout << colAveragesArr[i] << " ";
    }
    cout << "\n";

    cout << "Sum of lower triangle: " << sumLower << "\n";
    cout << "Sum of upper triangle: " << sumUpper << "\n";

    cout << "Element closest to average (" << averageMatrix << "): (" << closestRow << ", " << closestCol << ") = " << m[closestRow][closestCol] << "\n";

    getch();
    return 0;
}