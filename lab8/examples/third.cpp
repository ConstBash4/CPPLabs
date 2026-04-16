#include <iostream>
#include <fstream>
#include <conio.h>

const char fname[] = "NewFile";
using namespace std;

int main()
{
    // Создаем новый файл,
    // если только он уже не существует
    ofstream ofs(fname, ios::out);

    if (!ofs) // Проверка состояния потока
    {
        cout << "Wrong situation! The file " << fname
             << " cannot be opened." << endl;
        return 0;
    }
    else
    {
        ofs << "This line is written "
            << "to a new file";
        ofs.close(); // Закрываем файл
        fstream fs;  // Определяем новый объект
        // Открывает файл и устанавливает на EOF
        fs.open(fname, ios::out | ios::app);
        fs << endl << "Now an addition has been made to it";
        fs.close(); // Закрываем файл
        // Открываем файл как входной
        fstream ifs(fname, ios::in);

        if (ifs)
        {
            cout << "The old file contains "
                 << "..." << endl;
            char Line[80];
            ifs.getline(Line, sizeof(Line));
            cout << Line << endl;
        }
        else
        {
            cout << "Wrong situation "
                 << "when reopening "
                 << fname
                 << endl;
        }
    }
    _getch();
    return 0;
}
