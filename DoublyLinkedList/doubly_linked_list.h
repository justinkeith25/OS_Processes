#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

// Define the Node structure
typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

// Function prototypes
Node* createNode(int data);
void append(Node** head, int data);
void printList(Node* head);
void freeList(Node* head);

#endif // DOUBLY_LINKED_LIST_H