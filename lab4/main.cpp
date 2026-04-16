#include <iostream>
#include <conio.h>
#include <string.h>
using namespace std;

// Возвращает длину строки
int dlina1(char *str)
{
    return strlen(str);
}

// Возвращает длину строки
int dlina2(char *str)
{
    int length = 0;
    while (*str != '\0')
    {
        length++;
        str++;
    }
    return length;
}

// Возвращает длину строки
int dlina3(char *str)
{
    return string(str).size();
}

// Копирование строк
void kopir1(char *dst, char *src)
{
    // strcpy(dst, src); // копирует строку из src в dst
    size_t i = 0;
    while (src[i] != '\0')
    {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = '\0';
}

// Сравнивнение строк
int sravn1(char *str1, char *str2)
{
    // return strcmp(str1, str2); // возвращает 0, если строки равны
    int i = 0;

    while (str1[i] && str2[i] && str1[i] == str2[i])
        ++i;

    return (unsigned char)str1[i] - (unsigned char)str2[i];
}

// Конкатенация строк
void konkat1(char *dst, char *src)
{
    // strcat(dst, src);
    int i = 0;
    while (dst[i] != '\0')
        ++i;

    // Копируем src в конец dst
    int j = 0;
    while (src[j] != '\0')
    {
        dst[i + j] = src[j];
        ++j;
    }

    dst[i + j] = '\0';
}

// Генерация случайной строки
void generateRandomString(char *str)
{
    const char *chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int len = 10;
    for (int i = 0; i < len - 1; ++i)
    {
        // rand() возвращает псевдослучайное число, берется остаток от деления, чтобы получить псевдослучайный индекс для chars
        str[i] = chars[rand() % strlen(chars)];
    }
    str[len - 1] = '\0';
}

int main()
{
    // char str1[32] = "qwerty", str2[32] = "1234567890"; // статические массивы char

    // Выделение динамической памяти

    // malloc: выделяет память, но не инициализирует (содержит "мусор")
    // calloc: выделяет память и инициализирует нулями (в данном случае каждый элемент массива char будет содержать '\0')

    // char *str1 = (char *)malloc(32 * sizeof(char));
    // char *str2 = (char *)malloc(32 * sizeof(char));
    // char *str1 = (char *)calloc(32, sizeof(char));
    // char *str2 = (char *)calloc(32, sizeof(char));

    // Количество строк в массиве
    const int NUM_STRINGS = 5;
    char **strings = new char *[NUM_STRINGS]; // массив указателей на char

    // Выделение памяти для каждой строки
    for (int i = 0; i < NUM_STRINGS; ++i)
    {
        strings[i] = (char *)calloc(32, sizeof(char));
        // Проверка выделения памяти
        if (strings[i] == nullptr)
        {
            cout << "failed to allocate memory! str:" << i + 1 << endl;
            return 1;
        }
    }

    srand(time(0)); // Инициализация генератора случайных чисел
    for (int i = 0; i < NUM_STRINGS; ++i)
    {
        generateRandomString(strings[i]);
    }

    // Обработка каждой строки
    for (int i = 0; i < NUM_STRINGS; ++i)
    {
        cout << "String " << i + 1 << " = " << strings[i] << endl;
        cout << "Length (1): " << dlina1(strings[i]) << ", (2): " << dlina2(strings[i]) << ", (3): " << dlina3(strings[i]) << endl;

        char temp[32];

        kopir1(temp, strings[i]);
        cout << "Copy result: temp = " << temp << ", String = " << strings[i] << endl;

        int result = sravn1(temp, strings[i]);
        cout << "Comparison result: temp = " << temp << ", String = " << strings[i] << ", result = " << result << endl;

        konkat1(temp, strings[i]);
        cout << "Concatenation result: temp = " << temp << ", String = " << strings[i] << endl;
        cout << endl;
    }

    // Освобождение памяти
    for (int i = 0; i < NUM_STRINGS; ++i)
    {
        free(strings[i]);
    }
    delete[] strings;

    return 0;
}
