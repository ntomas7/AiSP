#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define min 10
#define max 100

struct node;
typedef struct node* position;

struct node {
    int element;
    position next;
};

int GetValueFromRange(int, int);
void PushRow(position, int);
void PushStack(position, int);
void Pop(position);
void PrintList(position);

int main()
{
    struct node stack, row;

    stack.next = NULL;
    row.next = NULL;

    int selection = 1;

    srand((unsigned)time(NULL));

    while (selection != 0)
    {
        printf("\n\n\t\t~ Menu ~\n");
        printf("\n\t 0. End program");
        printf("\n\t 1. Push on stack");
        printf("\n\t 2. Pop from stack");
        printf("\n\t 3. Push on row");
        printf("\n\t 4. Pop from row");
        printf("\n\nChoice:\t");

        scanf("%d", &selection);

        switch (selection)
        {
        case 1:
            PushStack(&stack, GetValueFromRange(min, max));
            PrintList(stack.next);
            break;

        case 2:
            Pop(&stack);
            PrintList(stack.next);
            break;

        case 3:
            PushRow(&row, GetValueFromRange(min, max));
            PrintList(row.next);
            break;

        case 4:
            Pop(&row);
            PrintList(row.next);
            break;

        case 0:
            printf("\nBye bye!\n");
            break;

        default:
            printf("\nWrong choice. Try again.\n");
        }
    }

    return 0;
}

int GetValueFromRange(int minValue, int maxValue)
{
    int value;

    value = rand() % (maxValue - minValue + 1) + minValue;

    return value;
}

void PrintList(position p)
{
    printf("\nElements contained:\n");

    while (p != NULL)
    {
        printf("%d ", p->element);
        p = p->next;
    }
}

void PushStack(position p, int value)
{
    position temp;

    temp = (position)malloc(sizeof(struct node));

    if (temp)
    {
        temp->element = value;
        temp->next = p->next;
        p->next = temp;

        printf("\nValue %d is about to be stored.\n", value);
    }
}

void PushRow(position p, int value)
{
    position temp;

    temp = (position)malloc(sizeof(struct node));

    if (temp)
    {
        temp->element = value;
        temp->next = NULL;

        while (p->next != NULL)
        {
            p = p->next;
        }

        p->next = temp;

        printf("\nValue %d is about to be stored.\n", value);
    }
}

void Pop(position p)
{
    position temp;

    if (p->next != NULL)
    {
        temp = p->next;

        printf("\nDeleted value: %d.\n", temp->element);

        p->next = temp->next;

        free(temp);
    }
    else
    {
        printf("\nList is empty!\n");
    }
}
