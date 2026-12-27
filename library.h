#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <time.h>

#define BOOK_FILE "books.dat"
#define ISSUE_FILE "issued.dat"
#define TITLE_LEN 60
#define AUTHOR_LEN 60
#define NAME_LEN 60

typedef struct
{
    int book_id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int quantity;
} BOOK;

typedef struct
{
    int issue_id;
    int book_id;
    int user_id;
    char user_name[NAME_LEN];
    time_t issue_date;
    time_t due_date;
    time_t return_date;
    double fine;
    int status; /* 1 = issued, 0 = returned */
} ISSUE;

void add_book(void);
void update_book(void);
void delete_book(void);
void search_book(void);
void display_books(void);
void issue_book(void);
void return_book(void);
void display_issued_books(void);
void save_data(void);

int read_int(const char *prompt);
void read_string(const char *prompt, char *buffer, size_t size);
void clear_input_buffer(void);
void print_date(time_t date_value);
int book_exists(int book_id, BOOK *result);
int write_book_record(const BOOK *book);
int update_book_record(const BOOK *book);

#endif
