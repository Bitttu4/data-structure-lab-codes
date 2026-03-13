/*Implement a program to insert, delete and search an element from array.*/
/*This program allows the user to insert, delete, and search elements in an array interactively.*/

#include <stdio.h>

#define MAX_SIZE 100

void insert(int arr[], int *size, int element)
{
    if (*size < MAX_SIZE)
    {
        arr[*size] = element;
        (*size)++;
    }
    else
    {
        printf("Array is full\n");
    }
}

void delete(int arr[], int *size, int element)
{
    int i, found = 0;
    for (i = 0; i < *size; i++)
    {
        if (arr[i] == element)
        {
            found = 1;
            break;
        }
    }
    if (found)
    {
        for (int j = i; j < *size - 1; j++)
        {
            arr[j] = arr[j + 1];
        }
        (*size)--;
    }
    else
    {
        printf("Element not found\n");
    }
}

int search(int arr[], int size, int element)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == element)
        {
            return i;
        }
    }
    return -1;
}

int main()
{
    int arr[MAX_SIZE];
    int size = 0;

    insert(arr, &size, 10);
    insert(arr, &size, 20);
    insert(arr, &size, 30);

    printf("Array after insertion: ");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    delete(arr, &size, 20);

    printf("Array after deletion: ");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int index = search(arr, size, 30);
    if (index != -1)
    {
        printf("Element found at index: %d\n", index);
    }
    else
    {
        printf("Element not found\n");
    }

    return 0;
}