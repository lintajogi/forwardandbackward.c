#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Node {
    char url[100];
    struct Node *prev, *next;
};
struct Node *current = NULL;

struct Node* createNode(char *url) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->url, url);
    newNode->prev = newNode->next = NULL;
    return newNode;
}
void visit(char *url) {
    struct Node *newPage = createNode(url);
    if (current != NULL && current->next != NULL) {
        struct Node *temp = current->next;
        while (temp != NULL) {
            struct Node *del = temp;
            temp = temp->next;
            free(del);
        }
        current->next = NULL;
    }

    if (current != NULL) {
        current->next = newPage;
        newPage->prev = current;
    }
    current = newPage;
    printf("Now at: %s\n", current->url);
}

void back() {
    if (current != NULL && current->prev != NULL) {
        current = current->prev;
        printf("Now at: %s\n", current->url);
    } else {
        printf("No previous page.\n");
    }
}
void forward() {
    if (current != NULL && current->next != NULL) {
        current = current->next;
        printf("Now at: %s\n", current->url);
    } else {
        printf("No forward page.\n");
    }
}
int main() {
    int choice;
    char url[100];
    while (1) {
        printf("\n0. Visit  1. Back  2. Forward  3. Exit\n");
        scanf("%d", &choice);
        if (choice == 0) {
            printf("Enter URL: ");
            scanf("%s", url);
            visit(url);
        } else if (choice == 1) {
            back();
        } else if (choice == 2) {
            forward();
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}