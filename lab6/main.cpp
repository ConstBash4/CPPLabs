#include "Stroka.h"
#include <iostream>
#include <conio.h>
using namespace std;

int main(void)
{
    Stroka s1("qwert"), s3, s4(s1), s5;
    s3.vvod();
    s3 = "asdfg";
    s3.vyvod();
    s5 = s1 + s3 + s4;
    cout << endl;
    cout << "length s5 = " << s5.dlina() << endl;
    s5.vyvod();
    cout << endl;
    if (s1 == s5)
        cout << "strings s1 and s5 are equal" << endl;
    else if (s1 == s4)
        cout << "strings s1 and s4 are equal" << endl;
    getch();
    return 0;
}
