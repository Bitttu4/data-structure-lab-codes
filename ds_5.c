#include <stdio.h>
#define MAX 5

// Simple Queue
typedef struct
{
    int arr[MAX];
    int front, rear;
} SimpleQueue;

// Circular Queue
typedef struct
{
    int arr[MAX];
    int front, rear;
} CircularQueue;

// Simple Queue Functions
void initSimpleQueue(SimpleQueue *q)
{
    q->front = q->rear = -1;
}

int isSimpleFull(SimpleQueue *q)
{
    return q->rear == MAX - 1;
}

int isSimpleEmpty(SimpleQueue *q)
{
    return q->front == -1 || q->front > q->rear;
}

int simpleInsert(SimpleQueue *q, int val)
{
    if (isSimpleFull(q))
        return 0;
    if (q->front == -1)
        q->front = 0;
    q->arr[++q->rear] = val;
    return 1;
}

int simpleDelete(SimpleQueue *q, int *deleted)
{
    if (isSimpleEmpty(q))
        return 0;
    *deleted = q->arr[q->front++];
    return 1;
}

void simpleDisplay(SimpleQueue *q)
{
    if (isSimpleEmpty(q))
    {
        printf("Simple Queue is Empty\n");
        return;
    }
    printf("Simple Queue: ");
    for (int i = q->front; i <= q->rear; i++)
        printf("%d ", q->arr[i]);
    printf("\n");
}

// Circular Queue Functions
void initCircularQueue(CircularQueue *q)
{
    q->front = q->rear = -1;
}

int isCircularFull(CircularQueue *q)
{
    return (q->front == (q->rear + 1) % MAX);
}

int isCircularEmpty(CircularQueue *q)
{
    return q->front == -1;
}

int circularInsert(CircularQueue *q, int val)
{
    if (isCircularFull(q))
        return 0;
    if (q->front == -1)
        q->front = q->rear = 0;
    else
        q->rear = (q->rear + 1) % MAX;
    q->arr[q->rear] = val;
    return 1;
}

int circularDelete(CircularQueue *q, int *deleted)
{
    if (isCircularEmpty(q))
        return 0;
    *deleted = q->arr[q->front];
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front = (q->front + 1) % MAX;
    return 1;
}

void circularDisplay(CircularQueue *q)
{
    if (isCircularEmpty(q))
    {
        printf("Circular Queue is Empty\n");
        return;
    }
    printf("Circular Queue: ");
    int i = q->front;
    while (1)
    {
        printf("%d ", q->arr[i]);
        if (i == q->rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}

// Print Menu
void printMenu()
{
    printf("\n1. INSERT\n2. DELETE\n3. DISPLAY\n4. Change Queue Type\n5. Exit\nEnter operation: ");
}

// Main Menu
int main()
{
    SimpleQueue sq;
    CircularQueue cq;
    int choice, val, qtype, running = 1, deleted;

    initSimpleQueue(&sq);
    initCircularQueue(&cq);

    // Select queue type once at the start
    printf("Choose Queue Type:\n1. Simple Queue\n2. Circular Queue\nEnter choice: ");
    scanf("%d", &qtype);

    while (running)
    {
        printMenu();
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value to insert: ");
            scanf("%d", &val);
            if (qtype == 1)
            {
                if (simpleInsert(&sq, val))
                    printf("Inserted %d into Simple Queue\n", val);
                else
                    printf("Simple Queue Overflow\n");
            }
            else if (qtype == 2)
            {
                if (circularInsert(&cq, val))
                    printf("Inserted %d into Circular Queue\n", val);
                else
                    printf("Circular Queue Overflow\n");
            }
            else
                printf("Invalid queue type\n");
            break;
        case 2:
            if (qtype == 1)
            {
                if (simpleDelete(&sq, &deleted))
                    printf("Deleted %d from Simple Queue\n", deleted);
                else
                    printf("Simple Queue Underflow\n");
            }
            else if (qtype == 2)
            {
                if (circularDelete(&cq, &deleted))
                    printf("Deleted %d from Circular Queue\n", deleted);
                else
                    printf("Circular Queue Underflow\n");
            }
            else
                printf("Invalid queue type\n");
            break;
        case 3:
            if (qtype == 1)
                simpleDisplay(&sq);
            else if (qtype == 2)
                circularDisplay(&cq);
            else
                printf("Invalid queue type\n");
            break;
        case 4:
            printf("Choose Queue Type:\n1. Simple Queue\n2. Circular Queue\nEnter choice: ");
            scanf("%d", &qtype);
            break;
        case 5:
            running = 0;
            break;
        default:
            printf("Invalid operation\n");
        }
    }
    return 0;
}
