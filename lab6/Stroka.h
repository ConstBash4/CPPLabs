#ifndef STROKA_H
#define STROKA_H

class Stroka
{
private:
    char* str;
    int size;

public:
    Stroka();
    Stroka(int size);
    Stroka(char *string);
    Stroka(const Stroka &s);
    ~Stroka();

    Stroka &operator=(const Stroka &s);
    Stroka operator+(const Stroka &s);
    int operator==(const Stroka &s);

    int dlina();
    void vvod();
    void vyvod();
};

#endif
