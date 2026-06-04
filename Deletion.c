#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node
{
    int data;
    struct Node *next;
};

// Global head pointer
struct Node *head = NULL;

/*
-----------------------------------
DELETE AT BEGINNING
-----------------------------------

Before

Head
 ↓
10 → 20 → 30 → NULL

Delete 10

Head
 ↓
20 → 30 → NULL
*/

void deleteBeginning()
{
    struct Node *temp;

    if(head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    temp = head;

    head = head->next;

    free(temp);
}

/*
-----------------------------------
DELETE AT END
-----------------------------------

Before

10 → 20 → 30 → NULL

Delete 30

10 → 20 → NULL
*/

void deleteEnd()
{
    struct Node *temp;
    struct Node *prev;

    if(head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    // Only one node
    if(head->next == NULL)
    {
        free(head);
        head = NULL;
        return;
    }

    temp = head;

    while(temp->next != NULL)
    {
        prev = temp;
        temp = temp->next;
    }

    prev->next = NULL;

    free(temp);
}

/*
-----------------------------------
DELETE IN MIDDLE
-----------------------------------

Before

10 → 20 → 30 → 40 → NULL

Delete 30

10 → 20 → 40 → NULL
*/

void deleteMiddle(int key)
{
    struct Node *temp;
    struct Node *prev;

    if(head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    // If first node matches
    if(head->data == key)
    {
        temp = head;
        head = head->next;
        free(temp);
        return;
    }

    temp = head;

    while(temp != NULL && temp->data != key)
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Key %d not found!\n", key);
        return;
    }

    prev->next = temp->next;

    free(temp);
}

/*
-----------------------------------
INSERT AT END
(Used only to create sample list)
-----------------------------------
*/

void insertEnd(int value)
{
    struct Node *newNode;
    struct Node *temp;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->next = NULL;

    if(head == NULL)
    {
        head = newNode;
        return;
    }

    temp = head;

    while(temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = newNode;
}

/*
-----------------------------------
DISPLAY LINKED LIST
-----------------------------------
*/

void display()
{
    struct Node *temp;

    temp = head;

    printf("Linked List: ");

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

/*
-----------------------------------
FREE ENTIRE LIST
-----------------------------------
*/

void freeList()
{
    struct Node *temp;

    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/*
-----------------------------------
MAIN FUNCTION
-----------------------------------
*/

int main()
{
    // Create initial list
    insertEnd(10);
    insertEnd(20);
    insertEnd(30);
    insertEnd(40);

    printf("Original List\n");
    display();

    printf("\nDelete at Beginning\n");
    deleteBeginning();
    display();

    printf("\nDelete at End\n");
    deleteEnd();
    display();

    printf("\nDelete in Middle (20)\n");
    deleteMiddle(20);
    display();

    freeList();

    return 0;
}