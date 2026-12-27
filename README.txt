LIBRARY MANAGEMENT SYSTEM - C

FILES
-----
main.c             Main menu
library.h          Structures, constants and function declarations
utility.c          Input helpers, date display and book-file helpers
book_add.c         Add a book
book_update.c      Update a book
book_delete.c      Delete a book
book_search.c      Search books
book_display.c     Display all books
book_issue.c       Issue a book (due date = 7 days)
book_return.c      Return a book (fine = Rs. 5 per late day)
issued_display.c   Display issue and return records
book_save.c        Save menu option

COMPILE USING GCC
-----------------
Open the terminal in this folder and run:

gcc -std=c11 -Wall -Wextra main.c utility.c book_add.c book_update.c book_delete.c book_search.c book_display.c book_issue.c book_return.c issued_display.c book_save.c -o library

RUN ON WINDOWS:
library.exe

RUN ON LINUX:
./library

NOTES
-----
1. books.dat and issued.dat are created automatically when required.
2. Keep all .c files and .h file in the same project folder.
3. This is a learning project using binary structure files.
4. Do not manually edit or delete the .dat files while the program is running.
5. The fine is Rs. 5 per late calendar day, based on the system date.
6. The issue record is identified by its generated Issue ID when returning a book.
