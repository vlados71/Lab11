#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

/* Prints the contents of an existing text file to the console; returns 1 on success, 0 on error */
int PrintTextFile(const char* fileName)
{
    FILE* fin;
    char line[256];

    if (fileName == NULL)
        return 0;

    fin = fopen(fileName, "r");
    if (fin == NULL)
        return 0;

    printf("\nContents of file \"%s\":\n", fileName);
    while (fgets(line, sizeof(line), fin) != NULL)
    {
        printf("%s", line);
    }
    printf("\n\n");

    fclose(fin);
    return 1;
}

/* Counts occurrences of adjacent characters ",-" in a single null-terminated line */
int CountCommaDashInLine(const char* line)
{
    int count = 0;
    size_t j;

    if (line == NULL)
        return 0;

    for (j = 0; line[j] != '\0' && line[j + 1] != '\0'; j++)
    {
        if (line[j] == ',' && line[j + 1] == '-')
            count++;
    }

    return count;
}

/* Calculates total occurrences of ",-" within lines of the text file; returns 1 on success, 0 on error */
int CountCommaDashInFile(const char* fileName, int* totalCount)
{
    FILE* fin;
    int ch;
    int prev = 0;
    int readError;

    if (fileName == NULL || totalCount == NULL)
        return 0;

    fin = fopen(fileName, "r");
    if (fin == NULL)
        return 0;

    *totalCount = 0;
    while ((ch = fgetc(fin)) != EOF)
    {
        if (ch == '\n')
        {
            /* Pair must belong to the same line */
            prev = 0;
        }
        else
        {
            if (prev == ',' && ch == '-')
                (*totalCount)++;
            prev = ch;
        }
    }

    readError = ferror(fin);
    fclose(fin);

    return readError ? 0 : 1;
}

/* Checks whether the file contains at least one pair ",-"; sets *exists to 1 or 0 */
int HasCommaDashInFile(const char* fileName, int* exists)
{
    int count = 0;

    if (exists == NULL)
        return 0;

    if (!CountCommaDashInFile(fileName, &count))
        return 0;

    *exists = (count > 0) ? 1 : 0;
    return 1;
}

#ifndef UNIT_TEST
int main(void)
{
    char fileName[260];
    int exists = 0;
    int count = 0;

    printf("Enter the name of an existing text file: ");
    if (fgets(fileName, sizeof(fileName), stdin) == NULL)
    {
        fprintf(stderr, "Error: failed to read file name.\n");
        return 1;
    }

    /* Remove trailing newline characters left by fgets */
    fileName[strcspn(fileName, "\r\n")] = '\0';

    if (fileName[0] == '\0')
    {
        fprintf(stderr, "Error: file name cannot be empty.\n");
        return 1;
    }

    if (!PrintTextFile(fileName))
    {
        fprintf(stderr, "Error: cannot open file \"%s\".\n", fileName);
        return 1;
    }

    if (!HasCommaDashInFile(fileName, &exists) || !CountCommaDashInFile(fileName, &count))
    {
        fprintf(stderr, "Error: failed to read file.\n");
        return 1;
    }

    if (exists)
    {
        printf("The file contains the character pair \",-\".\n");
        printf("Total count: %d\n", count);
    }
    else
    {
        printf("The file does not contain the character pair \",-\".\n");
    }

    return 0;
}
#endif