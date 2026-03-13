#include <stdio.h>
#define MAX 100

int stack[MAX];
int top = -1;

// Function to push an element onto the stack
void push(int value)
{
    if (top == MAX - 1)
    {
        printf("Stack Overflow! Cannot push %d\n", value);
    }
    else
    {
        stack[++top] = value;
        printf("%d pushed onto stack.\n", value);
    }
}

// Function to pop an element from the stack
int pop()
{
    if (top == -1)
    {
        printf("Stack Underflow! Cannot pop.\n");
        return -1;
    }
    else
    {
        int val = stack[top--];
        printf("%d popped from stack.\n", val);
        return val;
    }
}

// Function to peep at a specific position from top (1-based index)
int peep(int position)
{
    int index = top - position + 1;
    if (index < 0 || index > top)
    {
        printf("Invalid position for peep.\n");
        return -1;
    }
    else
    {
        printf("Element at position %d from top is %d\n", position, stack[index]);
        return stack[index];
    }
}

// Function to change the value at a specific position from top (1-based index)
void change(int position, int newValue)
{
    int index = top - position + 1;
    if (index < 0 || index > top)
    {
        printf("Invalid position for change.\n");
    }
    else
    {
        printf("Element at position %d from top changed from %d to %d\n", position, stack[index], newValue);
        stack[index] = newValue;
    }
}

// Function to display all elements in the stack
void display()
{
    if (top == -1)
    {
        printf("Stack is empty.\n");
    }
    else
    {
        printf("Stack elements (top to bottom):\n");
        for (int i = top; i >= 0; i--)
        {
            printf("%d\n", stack[i]);
        }
    }
}

int main()
{
    int choice, value, position, newValue;
    while (1)
    {
        printf("\nStack Operations Menu:\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEP\n");
        printf("4. CHANGE\n");
        printf("5. DISPLAY\n");
        printf("6. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter value to push: ");
            scanf("%d", &value);
            push(value);
            break;
        case 2:
            pop();
            break;
        case 3:
            printf("Enter position from top to peep: ");
            scanf("%d", &position);
            peep(position);
            break;
        case 4:
            printf("Enter position from top to change: ");
            scanf("%d", &position);
            printf("Enter new value: ");
            scanf("%d", &newValue);
            change(position, newValue);
            break;
        case 5:
            display();
            break;
        case 6:
            printf("Exiting program.\n");
            return 0;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}