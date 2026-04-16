#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Функция поиска подстроки в файле
// filename - имя исходного файла
// substring - искомая подстрока
// outputFile - имя файла для записи результатов
void searchSubstring(const char *filename, const char *substring, const char *outputFile)
{
    FILE *in = fopen(filename, "r");
    if (!in)
    {
        printf("File %s is not open for reading\n", filename);
        return;
    }

    FILE *out = fopen(outputFile, "w");
    if (!out)
    {
        printf("File %s is not open for writing\n", outputFile);
        fclose(in);
        return;
    }

    char line[1024];
    int line_num = 0;
    int total_matches = 0;

    fprintf(out, "Substring search results: \"%s\"\n\n", substring);

    while (fgets(line, sizeof(line), in))
    {
        line_num++;
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';

        int positions[100];
        int match_count = 0;
        char *ptr = line;

        while ((ptr = strstr(ptr, substring)) != NULL)
        {
            positions[match_count++] = ptr - line + 1;
            ptr++;
        }

        if (match_count > 0)
        {
            total_matches += match_count;
            fprintf(out, "Line %d: ", line_num);
            for (int i = 0; i < match_count; i++)
            {
                if (i > 0)
                    fprintf(out, ", ");
                fprintf(out, "position %d", positions[i]);
            }
            fprintf(out, "\n");
        }
    }

    fprintf(out, "\nOccurrences found: %d\n", total_matches);

    fclose(in);
    fclose(out);
    printf("Search results saved to file %s\n", outputFile);
}

int main(void)
{
    char name[50];
    char substring[100];
    FILE *in;

    printf("Enter file name: ");
    scanf("%s", name);

    if ((in = fopen(name, "r")))
    {
        int ch, empty_count = 0, non_empty_count = 0, total_count = 0;

        while ((ch = getc(in)) != EOF)
        {
            if (isprint(ch))
                non_empty_count++;
            else
                empty_count++;

            total_count++;
        }

        printf("Total number of characters: %d\n", total_count);
        printf("Non-blank characters: %d\n", non_empty_count);
        printf("Blank characters: %d\n", empty_count);
        fclose(in);
    }
    else
    {
        printf("File %s is not open\n", name);
    }

    printf("\nEnter a substring to search: ");
    scanf("%s", substring);

    searchSubstring(name, substring, "search_results.txt");

    return 0;
}