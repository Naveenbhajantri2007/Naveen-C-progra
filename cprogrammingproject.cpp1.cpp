#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct book {
    int id;
    char name[50];
    char author[50];
};

void addBook() {
    FILE *fp;
    struct book b;

    fp = fopen("library.dat", "ab");
    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &b.id);

    printf("Enter Book Name: ");
    scanf("%s", b.name);

    printf("Enter Author Name: ");
    scanf("%s", b.author);

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Book added successfully!\n");
}

void viewBooks() {
    FILE *fp;
    struct book b;

    fp = fopen("library.dat", "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- Library Books ---\n");
    while (fread(&b, sizeof(b), 1, fp)) {
        printf("Book ID: %d\n", b.id);
        printf("Book Name: %s\n", b.name);
        printf("Author: %s\n\n", b.author);
    }

    fclose(fp);
}

void searchBook() {
    FILE *fp;
    struct book b;
    int id, found = 0;

    fp = fopen("library.dat", "rb");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            printf("\nBook Found!\n");
            printf("Book ID: %d\n", b.id);
            printf("Book Name: %s\n", b.name);
            printf("Author: %s\n", b.author);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\nLibrary Management System\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Search Book\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                viewBooks();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);

    return 0;
}

