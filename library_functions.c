#include "library.h"

// Function to add a book
void addBook() {
    if (bookCount >= MAX) {
        printf("Book storage is full!\n");
        return;
    }

    struct Book *b = &books[bookCount];

    printf("\nEnter Book ID: ");
    scanf("%d", &b->id);

    // Check duplicate book ID
    for (register int i = 0; i < bookCount; i++) {
        if (books[i].id == b->id) {
            printf("Book ID already exists!\n");
            return;
        }
    }

    printf("Enter Book Title: ");
    scanf(" %49[^\n]", b->title);

    printf("Enter Author Name: ");
    scanf(" %49[^\n]", b->author);

    printf("Enter ID Type (1-ISBN, 2-Accession): ");
    scanf("%d", &b->idType);

    if (b->idType == 1) {
        printf("Enter ISBN: ");
        scanf("%19s", b->bookID.isbn);
    }
    else if (b->idType == 2) {
        printf("Enter Accession Number: ");
        scanf("%d", &b->bookID.accessionNo);
    }
    else {
        printf("Invalid ID type!\n");
        return;
    }

    b->available = 1;

    bookCount++;

    saveData();

    printf("\nBook added successfully!\n");
}

// Function to search a book
void searchBook() {
    int id, found = 0;

    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);

    for (register int i = 0; i < bookCount; i++) {
        struct Book *b = &books[i];

        if (b->id == id) {
            printf("\nBook Found!\n");
            printf("Book ID: %d\n", b->id);
            printf("Title: %s\n", b->title);
            printf("Author: %s\n", b->author);

            printf("Availability: %s\n",
                   b->available ? "Available" : "Issued");

            if (b->idType == 1)
                printf("ISBN: %s\n", b->bookID.isbn);
            else
                printf("Accession Number: %d\n",
                       b->bookID.accessionNo);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");
}

// Function to display all books
void displayBooks() {
    if (bookCount == 0) {
        printf("\nNo books available!\n");
        return;
    }

    printf("\n===== BOOK DETAILS =====\n");

    for (register int i = 0; i < bookCount; i++) {
        struct Book *b = &books[i];

        printf("\nBook ID: %d\n", b->id);
        printf("Title: %s\n", b->title);
        printf("Author: %s\n", b->author);

        printf("Status: %s\n",
               b->available ? "Available" : "Issued");
    }
}
