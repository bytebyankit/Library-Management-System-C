#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "library_records.dat"

struct Book {
    int id;
    char title[50];
    char author[50];
    int quantity;
    int issued;
    struct Book *next;
};

struct Book *head = NULL;

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Save linked list nodes to binary file
void saveToFile() {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) {
        printf("\n[Warning] Unable to save records to disk.\n");
        return;
    }
    struct Book *temp = head;
    while (temp != NULL) {
        fwrite(temp, sizeof(struct Book) - sizeof(struct Book *), 1, fp);
        temp = temp->next;
    }
    fclose(fp);
}

// Load records from binary file into a singly linked list
void loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return;

    struct Book buffer;
    struct Book *tail = NULL;

    while (fread(&buffer, sizeof(struct Book) - sizeof(struct Book *), 1, fp) == 1) {
        struct Book *newNode = (struct Book *)malloc(sizeof(struct Book));
        if (!newNode) break;
        *newNode = buffer;
        newNode->next = NULL;

        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    fclose(fp);
}

// Search node by ID
struct Book *findBookById(int id) {
    struct Book *temp = head;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

void addBook() {
    int id;
    printf("\nEnter Book ID: ");
    if (scanf("%d", &id) != 1) {
        clearBuffer();
        printf("\nInvalid ID!\n");
        return;
    }

    if (findBookById(id) != NULL) {
        printf("\nBook ID already exists!\n");
        return;
    }

    struct Book *newNode = (struct Book *)malloc(sizeof(struct Book));
    if (!newNode) {
        printf("\nMemory allocation failed!\n");
        return;
    }

    newNode->id = id;
    printf("Enter Book Title: ");
    scanf(" %49[^\n]", newNode->title);

    printf("Enter Author Name: ");
    scanf(" %49[^\n]", newNode->author);

    printf("Enter Quantity: ");
    if (scanf("%d", &newNode->quantity) != 1 || newNode->quantity <= 0) {
        clearBuffer();
        free(newNode);
        printf("\nInvalid quantity!\n");
        return;
    }

    newNode->issued = 0;
    newNode->next = head; // O(1) insertion at head
    head = newNode;

    saveToFile();
    printf("\nBook added and saved to disk!\n");
}

void displayBooks() {
    if (head == NULL) {
        printf("\nNo books available!\n");
        return;
    }

    printf("\n--------- BOOK CATALOG ---------\n");
    struct Book *temp = head;
    while (temp != NULL) {
        printf("\nBook ID: %d", temp->id);
        printf("\nTitle: %s", temp->title);
        printf("\nAuthor: %s", temp->author);
        printf("\nTotal: %d | Available: %d", temp->quantity, temp->quantity - temp->issued);
        printf("\n--------------------------------\n");
        temp = temp->next;
    }
}

void searchBook() {
    int choice;
    printf("\nSearch by: 1. Book ID  |  2. Title Keyword: ");
    if (scanf("%d", &choice) != 1) {
        clearBuffer();
        printf("\nInvalid input!\n");
        return;
    }

    if (choice == 1) {
        int id;
        printf("Enter Book ID: ");
        if (scanf("%d", &id) != 1) {
            clearBuffer();
            printf("\nInvalid ID!\n");
            return;
        }
        struct Book *b = findBookById(id);
        if (b) {
            printf("\n[Found] ID: %d | Title: %s | Author: %s | Available: %d\n",
                   b->id, b->title, b->author, b->quantity - b->issued);
        } else {
            printf("\nBook not found!\n");
        }
    } else if (choice == 2) {
        char keyword[50];
        int found = 0;
        printf("Enter Title Keyword: ");
        scanf(" %49[^\n]", keyword);

        struct Book *temp = head;
        while (temp != NULL) {
            if (strstr(temp->title, keyword) != NULL) {
                printf("\n[Found] ID: %d | Title: %s | Author: %s | Available: %d",
                       temp->id, temp->title, temp->author, temp->quantity - temp->issued);
                found = 1;
            }
            temp = temp->next;
        }
        if (found) printf("\n");
        else printf("\nNo matching book found!\n");
    }
}

void issueBook() {
    int id;
    printf("\nEnter Book ID to issue: ");
    if (scanf("%d", &id) != 1) {
        clearBuffer();
        printf("\nInvalid ID!\n");
        return;
    }

    struct Book *b = findBookById(id);
    if (!b) {
        printf("\nBook not found!\n");
    } else if (b->issued < b->quantity) {
        b->issued++;
        saveToFile();
        printf("\nBook issued successfully!\n");
    } else {
        printf("\nAll copies are currently issued!\n");
    }
}

void returnBook() {
    int id;
    printf("\nEnter Book ID to return: ");
    if (scanf("%d", &id) != 1) {
        clearBuffer();
        printf("\nInvalid ID!\n");
        return;
    }

    struct Book *b = findBookById(id);
    if (!b) {
        printf("\nBook not found!\n");
    } else if (b->issued > 0) {
        b->issued--;
        saveToFile();
        printf("\nBook returned successfully!\n");
    } else {
        printf("\nNo issued copies of this book!\n");
    }
}

void deleteBook() {
    int id;
    printf("\nEnter Book ID to delete: ");
    if (scanf("%d", &id) != 1) {
        clearBuffer();
        printf("\nInvalid ID!\n");
        return;
    }

    struct Book *curr = head, *prev = NULL;
    while (curr != NULL && curr->id != id) {
        prev = curr;
        curr = curr->next;
    }

    if (!curr) {
        printf("\nBook not found!\n");
        return;
    }

    if (curr->issued > 0) {
        printf("\nCannot delete a book with issued copies!\n");
        return;
    }

    if (prev == NULL) {
        head = curr->next;
    } else {
        prev->next = curr->next;
    }

    free(curr);
    saveToFile();
    printf("\nBook deleted and memory freed!\n");
}

void freeList() {
    struct Book *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    int choice = 0;
    loadFromFile();

    do {
        printf("\n================================");
        printf("\n   LIBRARY MANAGEMENT SYSTEM");
        printf("\n================================");
        printf("\n1. Add Book");
        printf("\n2. Display All Books");
        printf("\n3. Search Book (ID / Title)");
        printf("\n4. Issue Book");
        printf("\n5. Return Book");
        printf("\n6. Delete Book");
        printf("\n7. Exit");
        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf("\nInvalid input! Enter a number between 1 and 7.\n");
            continue;
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: deleteBook(); break;
            case 7: printf("\nRecords saved. Exiting...\n"); break;
            default: printf("\nInvalid choice! Try again.\n");
        }
    } while (choice != 7);

    freeList();
    return 0;
}
