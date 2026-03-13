// ... (previous code remains the same until main function) ...
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

void insertFront(struct Node **head, int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = *head;
    *head = newNode;
}

void insertEnd(struct Node **head, int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL)
    {
        *head = newNode;
        return;
    }

    struct Node *temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}

void insertAscending(struct Node **head, int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;

    if (*head == NULL || data < (*head)->data)
    {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    struct Node *current = *head;
    while (current->next != NULL && current->next->data < data)
        current = current->next;

    newNode->next = current->next;
    current->next = newNode;
}

void deleteFirst(struct Node **head)
{
    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    struct Node *temp = *head;
    *head = (*head)->next;
    free(temp);
}

void deleteBefore(struct Node **head, int position)
{
    if (*head == NULL || position <= 1)
    {
        printf("Cannot delete before this position\n");
        return;
    }

    struct Node *prev = NULL, *current = *head;
    int count = 1;

    while (current != NULL && count < position - 1)
    {
        prev = current;
        current = current->next;
        count++;
    }

    if (count != position - 1 || current == NULL)
    {
        printf("Position not found\n");
        return;
    }

    if (prev == NULL)
    {
        *head = current->next;
    }
    else
    {
        prev->next = current->next;
    }
    free(current);
}

void deleteAfter(struct Node **head, int position)
{
    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    struct Node *temp = *head;
    int count = 1;

    while (temp != NULL && count < position)
    {
        temp = temp->next;
        count++;
    }

    if (temp == NULL || temp->next == NULL)
    {
        printf("No node after this position\n");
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
    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}
void showMenu()
{
    printf("\n1. Insert at front\n");
    printf("2. Insert at end\n");
    printf("3. Insert in ascending order\n");
    printf("4. Delete first node\n");
    printf("5. Delete before position\n");
    printf("6. Delete after position\n");
    printf("7. Display\n");
    printf("8. Show Menu\n");
    printf("9. Exit\n");
}

int main()
{
    struct Node *head = NULL;
    int choice, data, position;

    showMenu(); // Show menu once at the start

    while (1)
    {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter data: ");
            scanf("%d", &data);
            insertFront(&head, data);
            break;
        case 2:
            printf("Enter data: ");
            scanf("%d", &data);
            insertEnd(&head, data);
            break;
        case 3:
            printf("Enter data: ");
            scanf("%d", &data);
            insertAscending(&head, data);
            break;
        case 4:
            deleteFirst(&head);
            break;
        case 5:
            printf("Enter position: ");
            scanf("%d", &position);
            deleteBefore(&head, position);
            break;
        case 6:
            printf("Enter position: ");
            scanf("%d", &position);
            deleteAfter(&head, position);
            break;
        case 7:
            display(head);
            break;
        case 8:
            showMenu();
            break;
        case 9:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}
