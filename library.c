
/* Library Management Mini System using Structures */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define LEN 50

struct Book {
    int id;
    char title[LEN];
    char author[LEN];
    int issued;              /* 0 = available, 1 = issued */
    char borrower[LEN];
};

struct Book library[MAX_BOOKS];
int count = 0;

/* Read one line of text without the newline */
void readText(const char *prompt, char *out, int size)
{
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(out, size, stdin) == NULL)
        exit(0);
    if (strchr(out, '\n') == NULL) {   /* discard the extra characters */
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    out[strcspn(out, "\n")] = '\0';
}

/* Read a number; returns -1 for invalid input */
int readNumber(const char *prompt)
{
    char line[LEN];
    int n;
    char extra;
    readText(prompt, line, sizeof line);
    if (sscanf(line, "%d %c", &n, &extra) != 1)
        return -1;
    return n;
}

/* Return the array position of a book, or -1 if not found */
int findBook(int id)
{
    int i;
    for (i = 0; i < count; i++)
        if (library[i].id == id)
            return i;
    return -1;
}

/* Ask for a Book ID and return its position, or -1 */
int askBook(void)
{
    int pos = findBook(readNumber("Enter Book ID: "));
    if (pos == -1)
        printf("Book not found.\n");
    return pos;
}

void printHeader(void)
{
    printf("\n%-6s %-28s %-20s %s\n", "ID", "Title", "Author", "Status");
    printf("----------------------------------------------------------------\n");
}

void printBook(const struct Book *b)
{
    printf("%-6d %-28.28s %-20.20s %s\n", b->id, b->title, b->author,
           b->issued ? "Issued" : "Available");
    if (b->issued)
        printf("       Issued to: %s\n", b->borrower);
}

void addBook(void)
{
    struct Book b;

    if (count == MAX_BOOKS) {
        printf("Library is full.\n");
        return;
    }
    b.id = readNumber("Enter Book ID: ");
    if (b.id <= 0) {
        printf("Book ID must be a positive number.\n");
        return;
    }
    if (findBook(b.id) != -1) {
        printf("Book ID already exists.\n");
        return;
    }
    readText("Enter Title: ", b.title, LEN);
    readText("Enter Author: ", b.author, LEN);
    if (b.title[0] == '\0' || b.author[0] == '\0') {
        printf("Title and author cannot be empty.\n");
        return;
    }
    b.issued = 0;
    b.borrower[0] = '\0';
    library[count++] = b;
    printf("Book added successfully.\n");
}

void displayBooks(void)
{
    int i;
    if (count == 0) {
        printf("No books in the library.\n");
        return;
    }
    printHeader();
    for (i = 0; i < count; i++)
        printBook(&library[i]);
}

void searchBook(void)
{
    int pos = askBook();
    if (pos != -1) {
        printHeader();
        printBook(&library[pos]);
    }
}

void issueBook(void)
{
    char name[LEN];
    int pos = askBook();
    if (pos == -1)
        return;
    if (library[pos].issued) {
        printf("Book is already issued.\n");
        return;
    }
    readText("Enter Borrower Name: ", name, LEN);
    if (name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    strcpy(library[pos].borrower, name);
    library[pos].issued = 1;
    printf("Book issued successfully.\n");
}

void returnBook(void)
{
    int pos = askBook();
    if (pos == -1)
        return;
    if (!library[pos].issued) {
        printf("This book was not issued.\n");
        return;
    }
    library[pos].issued = 0;
    library[pos].borrower[0] = '\0';
    printf("Book returned successfully.\n");
}

void deleteBook(void)
{
    int i;
    int pos = askBook();
    if (pos == -1)
        return;
    if (library[pos].issued) {
        printf("Cannot delete an issued book.\n");
        return;
    }
    for (i = pos; i < count - 1; i++)
        library[i] = library[i + 1];
    count--;
    printf("Book deleted successfully.\n");
}

int main(void)
{
    int choice;

    do {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n2. Display Books\n3. Search Book\n");
        printf("4. Issue Book\n5. Return Book\n6. Delete Book\n7. Exit\n");
        choice = readNumber("Enter your choice: ");

        switch (choice) {
        case 1: addBook();      break;
        case 2: displayBooks(); break;
        case 3: searchBook();   break;
        case 4: issueBook();    break;
        case 5: returnBook();   break;
        case 6: deleteBook();   break;
        case 7: printf("Thank you!\n"); break;
        default: printf("Invalid choice.\n");
        }
    } while (choice != 7);

    return 0;
}
