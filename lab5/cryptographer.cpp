#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Функция шифрования/дешифрования файла
// inputFile - имя входного файла
// outputFile - имя выходного файла
// key - ключ шифрования
void cryptFile(const char *inputFile, const char *outputFile, const char *key)
{
    FILE *in = fopen(inputFile, "rb");
    if (!in)
    {
        printf("File %s is not open for reading\n", inputFile);
        return;
    }

    FILE *out = fopen(outputFile, "wb");
    if (!out)
    {
        printf("File %s is not open for writing\n", outputFile);
        fclose(in);
        return;
    }

    int keyLen = strlen(key);
    int keyIndex = 0;
    int ch;

    while ((ch = getc(in)) != EOF)
    {
        // XOR-шифрование: c = c ^ key[i]
        ch = ch ^ key[keyIndex];
        putc(ch, out);

        // Циклическое использование ключа
        keyIndex = (keyIndex + 1) % keyLen;
    }

    fclose(in);
    fclose(out);
}

int main(int argc, char *argv[])
{
    char fileName[100];
    char key[100];

    printf("Enter the file name to be encrypted: ");
    scanf("%s", fileName);

    printf("Enter the encryption key: ");
    scanf("%s", key);

    // Проверка ключа
    if (strlen(key) == 0)
    {
        printf("The key cannot be empty\n");
        return 1;
    }

    // Шифрование
    cryptFile(fileName, "encrypted.txt", key);
    printf("The file is encrypted and saved in encrypted.txt\n");

    // Дешифрование
    cryptFile("encrypted.txt", "decrypted.txt", key);
    printf("The file is decrypted and saved to decrypted.txt\n");

    return 0;
}
