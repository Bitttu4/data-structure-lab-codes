#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *createNode(int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertEnd(struct Node **head, int data)
{
    struct Node *newNode = createNode(data);
    if (*head == NULL)
    {
        *head = newNode;
        newNode->next = *head;
        return;
    }
    struct Node *temp = *head;
    while (temp->next != *head)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->next = *head;
}

void insertBeforePosition(struct Node **head, int data, int position)
{
    if (*head == NULL || position <= 1)
    {
        struct Node *newNode = createNode(data);
        if (*head == NULL)
        {
            *head = newNode;
            newNode->next = *head;
        }
        else
        {
            struct Node *temp = *head;
            while (temp->next != *head)
            {
                temp = temp->next;
            }
            newNode->next = *head;
            *head = newNode;
            temp->next = *head;
        }
        return;
    }

    struct Node *temp = *head;
    int count = 1;
    while (count < position - 1 && temp->next != *head)
    {
        temp = temp->next;
        count++;
    }
    struct Node *newNode = createNode(data);
    newNode->next = temp->next;
    temp->next = newNode;
}

void deleteFirst(struct Node **head)
{
    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    if ((*head)->next == *head)
    {
        free(*head);
        *head = NULL;
        return;
    }
    struct Node *temp = *head;
    while (temp->next != *head)
    {
        temp = temp->next;
    }
    struct Node *toDelete = *head;
    *head = (*head)->next;
    temp->next = *head;
    free(toDelete);
}

void deleteAfterPosition(struct Node **head, int position)
{
    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    struct Node *temp = *head;
    int count = 1;
    while (count < position && temp->next != *head)
    {
        temp = temp->next;
        count++;
    }
    if (temp->next == *head)
    {
        printf("Position exceeds list length\n");
        return;
    }
    struct Node *toDelete = temp->next;
    temp->next = toDelete->next;
    free(toDelete);
}

void display(struct Node *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    struct Node *temp = head;
    do
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("head\n");
}

void showMenu()
{
    printf("\n=== Circular Linked List Operations ===\n");
    printf("1. Insert at end\n");
    printf("2. Insert before position\n");
    printf("3. Delete first node\n");
    printf("4. Delete after position\n");
    printf("5. Display list\n");
    printf("6. Show menu\n");
    printf("7. Exit\n");
}

int main()
{
    struct Node *head = NULL;
    int choice, data, position;
    showMenu();
    do
    {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter data: ");
            scanf("%d", &data);
            insertEnd(&head, data);
            break;
        case 2:
            printf("Enter data and position: ");
            scanf("%d %d", &data, &position);
            insertBeforePosition(&head, data, position);
            break;
        case 3:
            deleteFirst(&head);
            break;
        case 4:
            printf("Enter position: ");
            scanf("%d", &position);
            deleteAfterPosition(&head, position);
            break;
        case 5:
            display(head);
            break;
        case 6:
            showMenu();
            break;
        case 7:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 7);

    return 0;
}