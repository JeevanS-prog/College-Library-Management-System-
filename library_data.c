#include "library.h"

// Function to save data into file
void saveData() {
    FILE *fp;

    fp = fopen("library.dat", "wb");

    if (fp == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    fwrite(&bookCount, sizeof(int), 1, fp);

    fwrite(books, sizeof(struct Book), bookCount, fp);

    fwrite(&studentCount, sizeof(int), 1, fp);

    fwrite(students, sizeof(struct Student), studentCount, fp);

    fwrite(&transactionCount, sizeof(int), 1, fp);

    fwrite(transactions, sizeof(struct Transaction), transactionCount, fp);

    fclose(fp);
}

// Function to load data from file
void loadData() {
    FILE *fp;

    fp = fopen("library.dat", "rb");

    if (fp == NULL) {
        return;
    }

    if (fread(&bookCount, sizeof(int), 1, fp) != 1)
        goto error;

    if (bookCount < 0 || bookCount > MAX)
        goto error;

    if (fread(books, sizeof(struct Book), bookCount, fp) != (size_t)bookCount)
        goto error;

    if (fread(&studentCount, sizeof(int), 1, fp) != 1)
        goto error;

    if (studentCount < 0 || studentCount > MAX)
        goto error;

    if (fread(students, sizeof(struct Student), studentCount, fp) != (size_t)studentCount)
        goto error;

    if (fread(&transactionCount, sizeof(int), 1, fp) != 1)
        goto error;

    if (transactionCount < 0 || transactionCount > MAX)
        goto error;

    if (fread(transactions, sizeof(struct Transaction), transactionCount, fp) != (size_t)transactionCount)
        goto error;

    fclose(fp);
    return;

error:
    printf("Invalid or corrupted library file!\n");

    fclose(fp);

    bookCount = 0;
    studentCount = 0;
    transactionCount = 0;
}
