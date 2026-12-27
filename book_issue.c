#include "library.h"
#include <string.h>

static int next_issue_id(void)
{
    FILE *fp = fopen(ISSUE_FILE, "rb");
    ISSUE issue;
    int max_id = 0;

    if (fp == NULL)
        return 1;

    while (fread(&issue, sizeof(ISSUE), 1, fp) == 1)
        if (issue.issue_id > max_id)
            max_id = issue.issue_id;

    fclose(fp);
    return max_id + 1;
}

void issue_book(void)
{
    BOOK book;
    ISSUE issue;
    FILE *fp;
    struct tm due_tm;
    int book_id;

    printf("\n--- Issue Book ---\n");
    book_id = read_int("Enter Book ID: ");

    if (!book_exists(book_id, &book))
    {
        printf("Book not found.\n");
        return;
    }

    if (book.quantity <= 0)
    {
        printf("This book is currently unavailable.\n");
        return;
    }

    issue.user_id = read_int("Enter User ID: ");
    read_string("Enter User Name: ", issue.user_name, sizeof(issue.user_name));

    if (issue.user_id <= 0 || issue.user_name[0] == '\0')
    {
        printf("Invalid user details.\n");
        return;
    }

    issue.issue_id = next_issue_id();
    issue.book_id = book_id;
    issue.issue_date = time(NULL);
    issue.due_date = issue.issue_date;
    due_tm = *localtime(&issue.due_date);
    due_tm.tm_mday += 7;
    due_tm.tm_isdst = -1;
    issue.due_date = mktime(&due_tm);
    issue.return_date = (time_t)0;
    issue.fine = 0.0;
    issue.status = 1;

    fp = fopen(ISSUE_FILE, "ab");
    if (fp == NULL)
    {
        printf("Unable to open issued records file.\n");
        return;
    }

    if (fwrite(&issue, sizeof(ISSUE), 1, fp) != 1)
    {
        fclose(fp);
        printf("Unable to save issue record.\n");
        return;
    }
    fclose(fp);

    book.quantity--;
    if (!update_book_record(&book))
    {
        printf("Warning: issue saved, but book quantity could not be updated.\n");
        return;
    }

    printf("Book issued successfully.\n");
    printf("Issue ID: %d\nIssue Date: ", issue.issue_id);
    print_date(issue.issue_date);
    printf("\nDue Date: ");
    print_date(issue.due_date);
    printf("\n");
}
