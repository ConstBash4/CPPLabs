#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Функция извлечения номера страницы из строки вида "- 1 -"
int extractPageNumber(const char *line)
{
    int num = 0;
    int i = 0;

    // Пропускаем начальные пробелы и первый дефис
    while (line[i] && isspace(line[i]))
        i++;
    if (line[i] != '-')
        return -1;
    i++;

    // Пропускаем пробелы после дефиса
    while (line[i] && isspace(line[i]))
        i++;

    // Читаем номер
    if (!isdigit(line[i]))
        return -1;
    while (isdigit(line[i]))
    {
        num = num * 10 + (line[i] - '0');
        i++;
    }

    // Пропускаем пробелы и проверяем закрывающий дефис
    while (line[i] && isspace(line[i]))
        i++;
    if (line[i] != '-')
        return -1;

    return num;
}

// Проверка, является ли строка номером страницы
int isPageHeader(const char *line)
{
    return extractPageNumber(line) >= 0;
}

// Проверка, пустая ли строка
int isEmptyLine(const char *line)
{
    int i = 0;
    while (line[i])
    {
        if (!isspace(line[i]))
            return 0;
        i++;
    }
    return 1;
}

int main(void)
{
    char inName[100], outName[100];
    FILE *in, *out;

    printf("Enter the input file name: ");
    scanf("%s", inName);

    printf("Enter the output file name: ");
    scanf("%s", outName);

    in = fopen(inName, "r");
    if (!in)
    {
        printf("File %s is not open for reading\n", inName);
        return 1;
    }

    out = fopen(outName, "w");
    if (!out)
    {
        printf("File %s is not open for writing\n", outName);
        fclose(in);
        return 1;
    }

    char lines[1000][256]; // Буфер для хранения строк страницы
    int lineCount = 0;
    int currentPage = 0;
    int i;

    while (fgets(lines[lineCount], sizeof(lines[0]), in))
    {
        // Удаляем символ перевода строки в конце
        int len = strlen(lines[lineCount]);
        if (len > 0 && lines[lineCount][len - 1] == '\n')
            lines[lineCount][len - 1] = '\0';

        // Проверяем, является ли строка заголовком страницы
        if (isPageHeader(lines[lineCount]))
        {
            // Если это не первая страница, выводим предыдущую
            if (currentPage > 0)
            {
                // Выводим строки предыдущей страницы
                for (i = 0; i < lineCount; i++)
                {
                    if (!isEmptyLine(lines[i]))
                    {
                        fprintf(out, "%s\n", lines[i]);
                    }
                }
                // Выводим номер предыдущей страницы
                fprintf(out, "%d\n\n", currentPage);
            }

            // Начинаем новую страницу
            currentPage = extractPageNumber(lines[lineCount]);
            lineCount = 0;
        }
        else
        {
            lineCount++;
        }
    }

    // Выводим последнюю страницу
    if (currentPage > 0)
    {
        for (i = 0; i < lineCount; i++)
        {
            if (!isEmptyLine(lines[i]))
            {
                fprintf(out, "%s\n", lines[i]);
            }
        }
        fprintf(out, "%d\n", currentPage);
    }

    fclose(in);
    fclose(out);

    printf("Processing is complete. The result is saved in %s\n", outName);

    return 0;
}
