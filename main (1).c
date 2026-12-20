#include "library.h"

// Global arrays
struct Book books[MAX];
struct Student students[MAX];
struct Transaction transactions[MAX];

// Global variables
int bookCount = 0;
int studentCount = 0;
int transactionCount = 0;

// Extern variable definition
int libraryConfig = 7;

int main() {
    int choice;

    loadData();

    do {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Search Book\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Display Books\n");
        printf("6. Transaction Report\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                searchBook();
                break;

            case 3:
                issueBook();
                break;

            case 4:
                returnBook();
                break;

            case 5:
                displayBooks();
                break;

            case 6:
                generateReport();
                break;

            case 7:
                saveData();
                printf("Thank you for using Library Management System!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
