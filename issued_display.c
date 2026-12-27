#include "library.h"

void display_issued_books(void)
{
    FILE *fp = fopen(ISSUE_FILE, "rb");
    ISSUE issue;
    BOOK book;
    int found = 0;

    printf("\n--- Issued Book Records ---\n");

    if (fp == NULL)
    {
        printf("No issue records found.\n");
        return;
    }

    while (fread(&issue, sizeof(ISSUE), 1, fp) == 1)
    {
        if (book_exists(issue.book_id, &book))
            printf("\nBook Title: %s\n", book.title);
        else
            printf("\nBook Title: [Book record unavailable]\n");

        printf("Issue ID: %d\nBook ID: %d\nUser ID: %d\nUser Name: %s\n",
               issue.issue_id, issue.book_id, issue.user_id, issue.user_name);

        printf("Issue Date: ");
        print_date(issue.issue_date);
        printf("\nDue Date: ");
        print_date(issue.due_date);
        printf("\nReturn Date: ");
        print_date(issue.return_date);
        printf("\nFine: Rs. %.2f\nStatus: %s\n",
               issue.fine, issue.status ? "Issued" : "Returned");
        printf("----------------------------------------\n");

        found = 1;
    }

    if (!found)
        printf("No issue records available.\n");

    fclose(fp);
}
