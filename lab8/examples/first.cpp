#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <ctype.h>
using namespace std;

int main()
{
    char fname[15], c;
    cout << "Enter the input file name:";
    cin >> fname;
    // Открыли входной файл
    ifstream ifs(fname);
    if (ifs) // Проверем поток
    {
        cout << "Input file not open " << fname;
    }
    cout << "Enter the output file name";
    cin >> fname;
    // Открытие выходного файла
    ofstream ofs(fname);
    if (!ofs) // Проверим поток
    {
        cout << "Output file not open " << fname;
    }
    // Пока не произойдет ошибки, делаем:
    while (ifs && ofs)
    {
        ifs.get(c); // Чтение символа из файла
        // Переводим прочитанный символ в
        // верхний регистр
        c = toupper(c);
        ofs.put(c); // Запись символа в файл
        cout << ':';
        cout << endl
             << "The output file is an uppercase copy of the input file";
    }

    return 0;
}