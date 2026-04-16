#ifndef STROKA_H
#define STROKA_H

#include <iosfwd>

class Stroka
{
private:
    char* str;
    int size;

    void assignFrom(const char* string);

public:
    Stroka();
    Stroka(int size);
    Stroka(const char* string);
    Stroka(const Stroka &s);
    ~Stroka();

    Stroka &operator=(const Stroka &s);
    Stroka operator+(const Stroka &s) const;
    int operator==(const Stroka &s) const;

    int dlina() const;
    void vvod();
    void vyvod() const;

    friend std::ostream& operator<<(std::ostream& out, const Stroka& s);
    friend std::istream& operator>>(std::istream& in, Stroka& s);
};

#endif
