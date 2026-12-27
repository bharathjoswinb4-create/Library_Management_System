#include "library.h"

void return_book(void)
{
    FILE *fp;
    ISSUE issue;
    BOOK book;
    int issue_id, found = 0;
    time_t today;
    double seconds_late;
    int late_days;

    printf("\n--- Return Book ---\n");
    issue_id = read_int("Enter Issue ID: ");

    fp = fopen(ISSUE_FILE, "rb+");
    if (fp == NULL)
    {
        printf("No issue records found.\n");
        return;
    }

    while (1)
    {
        long position = ftell(fp);

        if (fread(&issue, sizeof(ISSUE), 1, fp) != 1)
            break;

        if (issue.issue_id == issue_id)
        {
            found = 1;

            if (issue.status == 0)
            {
                printf("This book has already been returned.\n");
                fclose(fp);
                return;
            }

            today = time(NULL);
            seconds_late = difftime(today, issue.due_date);
            late_days = (seconds_late > 0) ? (int)((seconds_late + 86399) / 86400) : 0;
            issue.return_date = today;
            issue.fine = late_days * 5.0;
            issue.status = 0;

            if (fseek(fp, position, SEEK_SET) != 0 ||
                fwrite(&issue, sizeof(ISSUE), 1, fp) != 1)
            {
                printf("Unable to update issue record.\n");
                fclose(fp);
                return;
            }

            fclose(fp);

            if (book_exists(issue.book_id, &book))
            {
                book.quantity++;
                if (!update_book_record(&book))
                    printf("Warning: book quantity could not be updated.\n");
            }

            printf("Book returned successfully.\nReturn Date: ");
            print_date(issue.return_date);
            printf("\nLate Days: %d\nFine Amount: Rs. %.2f\n", late_days, issue.fine);
            return;
        }
    }

    fclose(fp);

    if (!found)
        printf("Issue ID not found.\n");
}
