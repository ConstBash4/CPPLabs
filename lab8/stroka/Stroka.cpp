#include <iostream>
#include <iomanip>
#include "Stroka.h"
using namespace std;

void Stroka::assignFrom(const char* string)
{
    int len = 0;
    while (string[len] != '\0')
    {
        ++len;
    }

    if (size < len + 1)
    {
        delete[] str;
        size = len + 1;
        str = new char[size];
    }

    int i = 0;
    while (string[i] != '\0')
    {
        str[i] = string[i];
        ++i;
    }
    str[i] = '\0';
}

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

Stroka::Stroka(const char* string)
{
    size = 1;
    str = new char[size];
    str[0] = '\0';
    assignFrom(string);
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
        assignFrom(s.str);
    }
    return *this;
}

Stroka Stroka::operator+(const Stroka &s) const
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

int Stroka::operator==(const Stroka &s) const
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

int Stroka::dlina() const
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
    cin >> *this;
}

void Stroka::vyvod() const
{
    cout << *this;
}

ostream& operator<<(ostream& out, const Stroka& s)
{
    out << s.str;
    return out;
}

istream& operator>>(istream& in, Stroka& s)
{
    char buffer[1024];
    in >> setw(1024) >> buffer;
    if (in)
    {
        s.assignFrom(buffer);
    }
    return in;
}
