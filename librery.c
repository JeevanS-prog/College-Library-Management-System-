#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100
#define FINE_PER_DAY 2

// Global with external linkage (extern storage class)
int libraryConfig = 7;  // Maximum issue days

// Union to store alternative book ID
union BookID {
    char isbn[20];
    int accessionNo;
};

struct Book {
    int id;
    char title[50];
    char author[50];
    int available;
    union BookID bookID;
    int idType;  // 1 = ISBN, 2 = Accession number
};

struct Student {
    int studentID;
    char name[50];
};

struct Transaction {
    int bookID;
    int studentID;
    char bookTitle[50];
    char studentName[50];
    int issueDay;
    int returnDay;
    int fine;
    int returned;
};

struct Book books[MAX];
struct Student students[MAX];
struct Transaction transactions[MAX];

int bookCount = 0;
int studentCount = 0;
int transactionCount = 0;   // was missing

void addBook(void);
void searchBook(void);
void issueBook(void);
void returnBook(void);
void displayBooks(void);
void generateReport(void);
void saveData(void);
void loadData(void);

// Read one line; extra characters are discarded
void readText(const char *prompt, char *out, int size) {
    char line[256];

    do {
        printf("%s", prompt);
        if (fgets(line, sizeof line, stdin) == NULL)
            exit(0);    // input closed
        if (strchr(line, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }
        line[strcspn(line, "\n")] = '\0';
    } while (line[0] == '\0');

    snprintf(out, size, "%.*s", size - 1, line);
}

// Read a non-negative number, asking again on bad input
int readInt(const char *prompt) {
    char line[32], extra;
    int value;

    while (1) {
        readText(prompt, line, sizeof line);
        if (sscanf(line, "%d %c", &value, &extra) == 1 && value >= 0)
            return value;
        printf("Please enter a valid number.\n");
    }
}

int findBook(int id) {
	int i;
    for (i = 0; i < bookCount; i++)
        if (books[i].id == id)
            return i;
    return -1;
}

int findStudent(int id) {
	int i;
    for ( i = 0; i < studentCount; i++)
        if (students[i].studentID == id)
            return i;
    return -1;
}

void addBook(void) {
    if (bookCount >= MAX) {
        printf("Book storage is full!\n");
        return;
    }

    struct Book b = {0};

    b.id = readInt("\nEnter Book ID: ");
    if (findBook(b.id) != -1) {
        printf("Book ID already exists!\n");
        return;
    }

    readText("Enter Book Title: ", b.title, sizeof b.title);
    readText("Enter Author Name: ", b.author, sizeof b.author);
    b.idType = readInt("Enter Book ID Type (1-ISBN, 2-Accession): ");

    if (b.idType == 1) {
        readText("Enter ISBN: ", b.bookID.isbn, sizeof b.bookID.isbn);
    } else if (b.idType == 2) {
        b.bookID.accessionNo = readInt("Enter Accession Number: ");
    } else {
        printf("Invalid ID type!\n");
        return;
    }

    b.available = 1;
    books[bookCount++] = b;
    saveData();
    printf("\nBook added successfully!\n");
}

void searchBook(void) {
    int i = findBook(readInt("\nEnter Book ID to search: "));

    if (i == -1) {
        printf("Book not found!\n");
        return;
    }

    printf("\nBook Found!\n");
    printf("Book ID: %d\n", books[i].id);
    printf("Title: %s\n", books[i].title);
    printf("Author: %s\n", books[i].author);
    if (books[i].idType == 1)
        printf("ISBN: %s\n", books[i].bookID.isbn);
    else
        printf("Accession No: %d\n", books[i].bookID.accessionNo);
    printf("Availability: %s\n",
           books[i].available ? "Available" : "Issued");
}

void issueBook(void) {
    if (transactionCount >= MAX) {
        printf("Transaction storage is full!\n");
        return;
    }

    int i = findBook(readInt("\nEnter Book ID: "));

    if (i == -1) {
        printf("Book not found!\n");
        return;
    }
    if (!books[i].available) {
        printf("Book is already issued!\n");
        return;
    }

    int sid = readInt("Enter Student ID: ");
    int s = findStudent(sid);

    if (s == -1) {
        if (studentCount >= MAX) {
            printf("Student storage is full!\n");
            return;
        }
        s = studentCount;
        students[s].studentID = sid;
        readText("Enter Student Name: ", students[s].name,
                 sizeof students[s].name);
        studentCount++;
    } else {
        printf("Student: %s\n", students[s].name);
    }

    struct Transaction *t = &transactions[transactionCount];

    t->bookID = books[i].id;
    t->studentID = sid;
    strcpy(t->bookTitle, books[i].title);
    strcpy(t->studentName, students[s].name);
    t->issueDay = readInt("Enter Issue Day (day number): ");
    t->returnDay = 0;
    t->fine = 0;
    t->returned = 0;

    books[i].available = 0;
    transactionCount++;
    saveData();
    printf("\nBook issued successfully!\n");
}

// Static storage class: returns done in this run
int getReturnCount(void) {
    static int count = 0;
    return ++count;
}

void returnBook(void) {
    int id = readInt("\nEnter Book ID: ");
    int i;

    for (i = 0; i < transactionCount; i++) {
        struct Transaction *t = &transactions[i];

        if (t->bookID != id || t->returned)
            continue;

        int day = readInt("Enter Return Day (day number): ");
        if (day < t->issueDay) {
            printf("Return day cannot be before issue day (%d)!\n",
                   t->issueDay);
            return;
        }

        auto int overdue = day - t->issueDay - libraryConfig;
        if (overdue < 0)
            overdue = 0;

        t->returnDay = day;
        t->fine = overdue * FINE_PER_DAY;
        t->returned = 1;

        int b = findBook(id);
        if (b != -1)
            books[b].available = 1;

        saveData();
        printf("\nBook returned successfully!\n");
        printf("Overdue Days: %d\n", overdue);
        printf("Fine Amount: Rs.%d\n", t->fine);
        printf("Returns this session: %d\n", getReturnCount());
        return;
    }

    printf("No active issue transaction found!\n");
}

void displayBooks(void) {
	register int i;
    printf("\n------ BOOK DETAILS ------\n");

    if (bookCount == 0)
        printf("No books added yet.\n");

    for (i = 0; i < bookCount; i++) {
        printf("\nBook ID: %d", books[i].id);
        printf("\nTitle: %s", books[i].title);
        printf("\nAuthor: %s", books[i].author);
        printf("\nStatus: %s\n",
               books[i].available ? "Available" : "Issued");
    }
}

void generateReport(void) {
	register int i;-
    printf("\n------ TRANSACTION REPORT ------\n");

    if (transactionCount == 0)
        printf("No transactions yet.\n");

    for (i = 0; i < transactionCount; i++) {
        struct Transaction *t = &transactions[i];

        printf("\nBook: %s", t->bookTitle);
        printf("\nStudent: %s", t->studentName);
        printf("\nIssue Day: %d", t->issueDay);
        printf("\nReturn Day: %d", t->returnDay);
        printf("\nFine: Rs.%d", t->fine);
        printf("\nStatus: %s\n",
               t->returned ? "Returned" : "Not Returned");
    }
}

void saveData(void) {
    FILE *fp = fopen("library.dat", "wb");

    if (fp == NULL) {
        printf("File opening error!\n");
        return;
    }

    fwrite(&bookCount, sizeof(int), 1, fp);
    fwrite(books, sizeof(struct Book), bookCount, fp);
    fwrite(&studentCount, sizeof(int), 1, fp);
    fwrite(students, sizeof(struct Student), studentCount, fp);
    fwrite(&transactionCount, sizeof(int), 1, fp);
    fwrite(transactions, sizeof(struct Transaction), transactionCount, fp);

    if (fclose(fp) != 0)
        printf("Error while saving data!\n");
}

// Read a count and that many records
static int loadBlock(FILE *fp, void *arr, size_t size, int *count) {
    if (fread(count, sizeof(int), 1, fp) != 1 || *count < 0 || *count > MAX)
        return 0;
    return fread(arr, size, *count, fp) == (size_t)*count;
}

void loadData(void) {
    FILE *fp = fopen("library.dat", "rb");

    if (fp == NULL)
        return;

    if (!loadBlock(fp, books, sizeof(struct Book), &bookCount) ||
        !loadBlock(fp, students, sizeof(struct Student), &studentCount) ||
        !loadBlock(fp, transactions, sizeof(struct Transaction),
                   &transactionCount)) {
        printf("Invalid library data file!\n");
        bookCount = studentCount = transactionCount = 0;
    }

    fclose(fp);
}

int main(void) {
    int choice;

    loadData();

    do {
        printf("\n\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n2. Search Book\n3. Issue Book\n");
        printf("4. Return Book\n5. Display Books\n");
        printf("6. Generate Transaction Report\n7. Exit\n");

        choice = readInt("\nEnter your choice: ");

        switch (choice) {
            case 1: addBook(); break;
            case 2: searchBook(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: displayBooks(); break;
            case 6: generateReport(); break;
            case 7:
                saveData();
                printf("Thank you for using Library System!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 7);

    return 0;
}
