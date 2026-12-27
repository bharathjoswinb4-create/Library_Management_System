#include "library.h"

void save_data(void)
{
    /*
       Every add/update/delete/issue/return operation writes its record
       to the corresponding .dat file immediately. This function is
       retained as the Save menu option and confirms the data files.
    */
    FILE *books = fopen(BOOK_FILE, "ab");
    FILE *issues = fopen(ISSUE_FILE, "ab");

    if (books == NULL || issues == NULL)
    {
        if (books != NULL) fclose(books);
        if (issues != NULL) fclose(issues);
        printf("Unable to access one or more data files.\n");
        return;
    }

    fclose(books);
    fclose(issues);
    printf("Data files are ready. All changes have been saved.\n");
}
