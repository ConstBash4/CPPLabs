#include <fstream>
#include <iostream>
#include <string>

using namespace std;

void cryptFile(const string& inputFile, const string& outputFile, const string& key)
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

    return 0;
}
