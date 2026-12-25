# Library-Management-Mini-System
This is a c program created by us a team of 3 members studying ECE at Bannari 
enu-driven C program that manages library books using an array of structures.

## Features
- Add, display, search and delete books
- Issue a book to a borrower and return it
- Rejects duplicate IDs, invalid numbers, and deletion of issued books

## Structure used
```c
struct Book {
    int id;
    char title[50];
    char author[50];
    int issued;          /* 0 = available, 1 = issued */
    char borrower[50];
};
```

## How to run
```
gcc library.c -o library
./library          (Windows: library.exe)
```

## Sample output
### Adding a book
![Add book](screenshots/1_add_book.png)
### Displaying books
![Display books](screenshots/2_display_books.png)
### Issuing a book
![Issue book](screenshots/3_issue_book.png)
### Searching, returning and deleting
![Search, return, delete](screenshots/4_search_return_delete.png)

## Limitations
- Data is stored in memory and is lost when the program exits
- Holds up to 100 books

## Team
- NIVASH RAJ D (7376261EC326)
