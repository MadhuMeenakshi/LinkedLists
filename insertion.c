
#include <stdio.h>
#include <stdlib.h>

// Node           ure
typedef struct 
{
    int data;
    struct Node *next;
}Node;

// Global head pointer
           Node *head = NULL;


/*Before

Head
 ↓
10 → 20 → 30

Insert 5

Head
 ↓
5 → 10 → 20 → 30*/



// Insert at beginning
void insertBeginning(int value)
{
    Node *newNode;

    newNode = malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = value;
    newNode->next = head;
    head = newNode;
}

/*Before

10 → 20 → 30 → NULL

Insert 40

10 → 20 → 30 → 40 → NULL*/

void insertEnd(int value)
{
               Node *newNode;
               Node *temp;

    newNode = malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;

    // If list is empty
    if (head == NULL)
    {
        head = newNode;
        return;
    }

    temp = head;

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = newNode;
}

/*
Before

10 → 20 → 30

After

10 → 20 → 25 → 30*/

void insertMiddle(int key, int value)
{
               Node *temp;
               Node *newNode;

    temp = head;

    while (temp != NULL)
    {
        if (temp->data == key)
        {
            newNode = malloc(sizeof(Node));

            if (newNode == NULL)
            {
                printf("Memory allocation failed!\n");
                return;
            }

            newNode->data = value;

            newNode->next = temp->next;
            temp->next = newNode;

            return;
        }

        temp = temp->next;
    }

    printf("Key %d not found!\n", key);
}

// Display linked list
void display()
{
               Node *temp;

    temp = head;

    printf("Linked List: ");

    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// Free all allocated memory
void freeList()
{
               Node *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main()
{
    printf("Insertion at Beginning\n");
    insertBeginning(20);
    insertBeginning(10);

    display();

    printf("\nInsertion at End\n");
    insertEnd(40);

    display();

    printf("\nInsertion in Middle\n");
    insertMiddle(20, 30);

    display();

    freeList();

    return 0;
}