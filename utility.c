#include "library.h"
#include <string.h>
#include <stdlib.h>

void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

int read_int(const char *prompt)
{
    char line[100];
    char extra;
    int value;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL)
            return 0;

        if (sscanf(line, " %d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input. Please enter a whole number.\n");
    }
}

void read_string(const char *prompt, char *buffer, size_t size)
{
    size_t len;

    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n')
        buffer[len - 1] = '\0';
    else
        clear_input_buffer();
}

void print_date(time_t date_value)
{
    struct tm *tm_info;
    char output[20];

    if (date_value == (time_t)0)
    {
        printf("Not returned");
        return;
    }

    tm_info = localtime(&date_value);

    if (tm_info == NULL)
    {
        printf("Invalid date");
        return;
    }

    strftime(output, sizeof(output), "%d-%m-%Y", tm_info);
    printf("%s", output);
}

int book_exists(int book_id, BOOK *result)
{
    FILE *fp = fopen(BOOK_FILE, "rb");
    BOOK book;

    if (fp == NULL)
        return 0;

    while (fread(&book, sizeof(BOOK), 1, fp) == 1)
    {
        if (book.book_id == book_id)
        {
            if (result != NULL)
                *result = book;

            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int write_book_record(const BOOK *book)
{
    FILE *fp = fopen(BOOK_FILE, "ab");

    if (fp == NULL)
    {
        perror("Unable to open books file");
        return 0;
    }

    if (fwrite(book, sizeof(BOOK), 1, fp) != 1)
    {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

int update_book_record(const BOOK *updated)
{
    FILE *fp = fopen(BOOK_FILE, "rb+");
    BOOK book;

    if (fp == NULL)
        return 0;

    while (1)
    {
        long position = ftell(fp);

        if (fread(&book, sizeof(BOOK), 1, fp) != 1)
            break;

        if (book.book_id == updated->book_id)
        {
            if (fseek(fp, position, SEEK_SET) != 0)
            {
                fclose(fp);
                return 0;
            }

            if (fwrite(updated, sizeof(BOOK), 1, fp) != 1)
            {
                fclose(fp);
                return 0;
            }

            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}
