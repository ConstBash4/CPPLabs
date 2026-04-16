#include <iostream>
#include "Stroka.h"
using namespace std;

Stroka::Stroka()
{
    size = 80;
    str = new char[size];
    str[0] = '\0';
}

Stroka::Stroka(int size)
{
    this->size = size;
    str = new char[size];
    str[0] = '\0';
}

Stroka::Stroka(char *string)
{
    int len = 0;
    while (string[len] != '\0')
    {
        ++len;
    }
    size = len + 1;
    str = new char[size];
    
    int i = 0;
    while (string[i] != '\0')
    {
        str[i] = string[i];
        ++i;
    }
    str[i] = '\0';
}

Stroka::Stroka(const Stroka &s)
{
    size = s.size;
    str = new char[size];
    
    int i = 0;
    while (s.str[i] != '\0')
    {
        str[i] = s.str[i];
        ++i;
    }
    str[i] = '\0';
}

Stroka::~Stroka()
{
    delete[] str;
}

Stroka &Stroka::operator=(const Stroka &s)
{
    if (this != &s)
    {
        delete[] str;
        size = s.size;
        str = new char[size];
        
        int i = 0;
        while (s.str[i] != '\0')
        {
            str[i] = s.str[i];
            ++i;
        }
        str[i] = '\0';
    }
    return *this;
}

Stroka Stroka::operator+(const Stroka &s)
{
    int len1 = 0;
    while (str[len1] != '\0')
    {
        ++len1;
    }

    int len2 = 0;
    while (s.str[len2] != '\0')
    {
        ++len2;
    }

    int newSize = len1 + len2 + 1;
    Stroka result(newSize);
    
    int i = 0;
    while (str[i] != '\0')
    {
        result.str[i] = str[i];
        ++i;
    }
    
    int j = 0;
    while (s.str[j] != '\0')
    {
        result.str[i + j] = s.str[j];
        ++j;
    }
    result.str[i + j] = '\0';
    
    return result;
}

int Stroka::operator==(const Stroka &s)
{
    int i = 0;
    while (str[i] != '\0' && s.str[i] != '\0')
    {
        if (str[i] != s.str[i])
            return 0;
        ++i;
    }
    if (str[i] == s.str[i])
        return 1;
    else
        return 0;
}

int Stroka::dlina()
{
    int i = 0;
    while (str[i] != '\0')
    {
        ++i;
    }
    return i;
}

void Stroka::vvod()
{
    cin >> str;
}

void Stroka::vyvod()
{
    cout << str;
}
