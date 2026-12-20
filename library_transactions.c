#include "library.h"

// Function to issue a book
void issueBook() {
    int id, found = 0;

    if (transactionCount >= MAX ||
        studentCount >= MAX) {
        printf("Transaction or student storage is full!\n");
        return;
    }

    printf("\nEnter Book ID: ");
    scanf("%d", &id);

    for (register int i = 0; i < bookCount; i++) {

        if (books[i].id == id) {
            found = 1;

            if (!books[i].available) {
                printf("Book is already issued!\n");
                return;
            }

            struct Student *s = &students[studentCount];
            struct Transaction *t =
                &transactions[transactionCount];

            printf("Enter Student ID: ");
            scanf("%d", &s->studentID);

            printf("Enter Student Name: ");
            scanf(" %49[^\n]", s->name);

            t->bookID = books[i].id;
            t->studentID = s->studentID;

            strcpy(t->bookTitle, books[i].title);
            strcpy(t->studentName, s->name);

            printf("Enter Issue Day: ");
            scanf("%d", &t->issueDay);

            t->returnDay = 0;
            t->fine = 0;
            t->returned = 0;

            books[i].available = 0;

            studentCount++;
            transactionCount++;

            saveData();

            printf("\nBook issued successfully!\n");
            return;
        }
    }

    if (!found)
        printf("Book not found!\n");
}

// Function to return a book
void returnBook() {
    int id, day, found = 0;

    // Static storage class
    static int returnCount = 0;

    printf("\nEnter Book ID: ");
    scanf("%d", &id);

    printf("Enter Return Day: ");
    scanf("%d", &day);

    for (register int i = 0; i < transactionCount; i++) {

        struct Transaction *t = &transactions[i];

        if (t->bookID == id && t->returned == 0) {

            if (day < t->issueDay) {
                printf("Return day cannot be before issue day!\n");
                return;
            }

            t->returnDay = day;

            // Auto storage class
            auto int fine = 0;

            int overdue = day - t->issueDay - libraryConfig;

            if (overdue > 0) {
                fine = overdue * FINE_PER_DAY;
            }

            t->fine = fine;
            t->returned = 1;

            for (register int j = 0; j < bookCount; j++) {
                if (books[j].id == id) {
                    books[j].available = 1;
                    break;
                }
            }

            returnCount++;

            saveData();

            printf("\nBook returned successfully!\n");
            printf("Overdue Days: %d\n",
                   overdue > 0 ? overdue : 0);

            printf("Fine Amount: Rs.%d\n", fine);
            printf("Total Returns This Session: %d\n",
                   returnCount);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("No active transaction found!\n");
}
