#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <conio.h>

using namespace std;

class StreamStateController
{
public:
    static void setEofState(ios &stream)
    {
        stream.setstate(ios::eofbit);
    }

    static void setFailState(ios &stream)
    {
        stream.setstate(ios::failbit);
    }

    static void setBadState(ios &stream)
    {
        stream.setstate(ios::badbit);
    }

    static void resetState(ios &stream)
    {
        stream.clear();
    }

    static void printState(const ios &stream)
    {
        cout << "good = " << stream.good()
             << ", eof = " << stream.eof()
             << ", fail = " << stream.fail()
             << ", bad = " << stream.bad() << endl;
    }
};

void cryptFile(const string &inputFile, const string &outputFile, const string &key)
{
    ifstream in(inputFile, ios::binary);
    if (!in)
    {
        cout << "File " << inputFile << " is not open for reading" << endl;
        return;
    }

    ofstream out(outputFile, ios::binary);
    if (!out)
    {
        cout << "File " << outputFile << " is not open for writing" << endl;
        return;
    }

    int keyIndex = 0;
    char ch;

    while (in.get(ch))
    {
        ch = static_cast<char>(ch ^ key[keyIndex]);
        out.put(ch);
        keyIndex = (keyIndex + 1) % key.length();
    }

    cout << "Input stream state after reading: ";
    StreamStateController::printState(in);
}

int main()
{
    string fileName;
    string key;

    cout << "Enter the file name to be encrypted: ";
    cin >> fileName;

    cout << "Enter the encryption key: ";
    cin >> key;

    if (key.empty())
    {
        cout << "The key cannot be empty" << endl;
        return 1;
    }

    cryptFile(fileName, "encrypted.txt", key);
    cout << "The file is encrypted and saved in encrypted.txt" << endl;

    cryptFile("encrypted.txt", "decrypted.txt", key);
    cout << "The file is decrypted and saved to decrypted.txt" << endl;

    stringstream stateDemo;
    cout << "Initial stringstream state: ";
    StreamStateController::printState(stateDemo);

    StreamStateController::setFailState(stateDemo);
    cout << "After failbit setup: ";
    StreamStateController::printState(stateDemo);

    StreamStateController::setBadState(stateDemo);
    cout << "After badbit setup: ";
    StreamStateController::printState(stateDemo);

    StreamStateController::setEofState(stateDemo);
    cout << "After eofbit setup: ";
    StreamStateController::printState(stateDemo);

    StreamStateController::resetState(stateDemo);
    cout << "After reset: ";
    StreamStateController::printState(stateDemo);

    _getch();
    return 0;
}
