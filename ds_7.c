#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;

// Function to print the menu
void printMenu()
{
    printf("\nDoubly Linked List Operations:\n");
    printf("1. Insert at front\n");
    printf("2. Insert at end\n");
    printf("3. Delete last node\n");
    printf("4. Delete before position\n");
    printf("5. Display\n");
    printf("6. Exit\n");
    printf("7. Show menu\n");
}

// Insert at front
void insertFront(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = head;

    if (head != NULL)
        head->prev = newNode;
    head = newNode;
}

// Insert at end
void insertEnd(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL)
    {
        newNode->prev = NULL;
        head = newNode;
        return;
    }

    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

// Delete last node
void deleteLast()
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    if (head->next == NULL)
    {
        free(head);
        head = NULL;
        return;
    }

    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->prev->next = NULL;
    free(temp);
}

// Delete node before position
void deleteBeforePos(int pos)
{
    if (head == NULL || pos <= 1)
    {
        printf("Deletion not possible\n");
        return;
    }

    struct Node *temp = head;
    int count = 1;

    while (count < pos - 1 && temp != NULL)
    {
        temp = temp->next;
        count++;
    }

    if (temp == NULL || temp->prev == NULL)
    {
        printf("Position not found\n");
        return;
    }

    struct Node *nodeToDelete = temp->prev;
    if (nodeToDelete == head)
    {
        head = temp;
        head->prev = NULL;
    }
    else
    {
        nodeToDelete->prev->next = temp;
        temp->prev = nodeToDelete->prev;
    }
    free(nodeToDelete);
}

// Display list
void display()
{
    struct Node *temp = head;
    if (temp == NULL)
    {
        printf("List is empty\n");
        return;
    }
    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main()
{
    int choice, value, pos;

    printMenu(); // Show menu once at the start

    while (1)
    {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value to insert: ");
            scanf("%d", &value);
            insertFront(value);
            break;

        case 2:
            printf("Enter value to insert: ");
            scanf("%d", &value);
            insertEnd(value);
            break;

        case 3:
            deleteLast();
            break;

        case 4:
            printf("Enter position: ");
            scanf("%d", &pos);
            deleteBeforePos(pos);
            break;

        case 5:
            display();
            break;

        case 6:
            exit(0);

        case 7:
            printMenu();
            break;

        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}