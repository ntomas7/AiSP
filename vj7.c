#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

struct _Cvor;
typedef struct _Cvor* Position;

struct _Cvor
{
    int Element;
    int Priority;
    Position Next;
};

int GetValueFromRange(int, int);
int PushStack(Position, int, int);
int PopStack(Position, int);
void PrintStack(Position, int);
void PushQueue(Position, int);
void PopQueue(Position);
void PrintQueue(Position);

int main(void)
{
    struct _Cvor S, R;
    char izbor = 0;
    int n = 0;
    int max = 0;

    S.Next = NULL;
    S.Element = -1;
    R.Next = NULL;

    srand((unsigned)time(NULL));

    while (max < 5 || max > 20)
    {
        printf("\r\nUnesite velicinu stoga <5-20> : ");
        scanf("%d", &max);

        if (max < 5 || max > 20)
            printf("\r\nPogresan unos!");
    }

    while (izbor != 'K' && izbor != 'k')
    {
        printf("\r\n\t\t********************");
        printf("\r\n\t\t*** IZBORNIK ***");
        printf("\r\n\t\t********************");
        printf("\r\n");
        printf("\r\n\t\t1.\tPush na stog");
        printf("\r\n\t\t2.\tPop sa stoga");
        printf("\r\n\t\t3.\tPush na red");
        printf("\r\n\t\t4.\tPop sa reda");
        printf("\r\n\t\tk.\tKraj programa");
        printf("\r\n\r\nIzbor : ");

        scanf(" %c", &izbor);

        switch (izbor)
        {
        case '1':
            if (n == max)
            {
                printf("\r\nStog je pun! Brise se zadnji element.");

                n = PopStack(&S, n);
            }

            n = PushStack(&S, GetValueFromRange(10, 100), n);

            PrintStack(S.Next, n);
            break;

        case '2':
            if (n > 0)
                n = PopStack(&S, n);
            else
                printf("\r\nStog je prazan!\r\n");

            PrintStack(S.Next, n);
            break;

        case '3':
            PushQueue(&R, GetValueFromRange(10, 100));
            PrintQueue(R.Next);
            break;

        case '4':
            PopQueue(&R);
            PrintQueue(R.Next);
            break;

        case 'K':
        case 'k':
            printf("\r\nKraj programa!\r\n");
            break;

        default:
            printf("\r\nPogresan izbor!\r\nPokusajte ponovno.\r\n");
        }
    }

    while (S.Next != NULL)
        n = PopStack(&S, n);

    while (R.Next != NULL)
        PopQueue(&R);

    return 0;
}

int GetValueFromRange(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

int PushStack(Position P, int x, int n)
{
    Position q;
    Position last;

    q = (Position)malloc(sizeof(struct _Cvor));

    if (q == NULL)
        return n;

    q->Element = x;

    if (P->Next == NULL)
    {
        P->Next = q;
        q->Next = q;
    }
    else
    {
        last = P->Next;

        while (last->Next != P->Next)
            last = last->Next;

        q->Next = P->Next;
        P->Next = q;
        last->Next = q;
    }

    printf("\r\nNa stog se sprema %d.", x);

    return n + 1;
}

int PopStack(Position P, int n)
{
    Position tmp;
    Position last;

    if (P->Next == NULL)
        return n;

    tmp = P->Next;

    printf("\r\nSa stoga se skida %d.", tmp->Element);

    if (tmp->Next == tmp)
    {
        P->Next = NULL;
    }
    else
    {
        last = tmp;

        while (last->Next != tmp)
            last = last->Next;

        P->Next = tmp->Next;
        last->Next = P->Next;
    }

    free(tmp);

    return n - 1;
}

void PrintStack(Position P, int n)
{
    printf("\r\n\r\nU stogu se nalaze %d elemenata:\r\n", n);

    while (n > 0)
    {
        printf(" %d", P->Element);
        P = P->Next;
        n--;
    }
}

void PushQueue(Position P, int x)
{
    Position q;

    q = (Position)malloc(sizeof(struct _Cvor));

    if (q == NULL)
        return;

    q->Element = x;
    q->Priority = GetValueFromRange(1, 5);

    while (P->Next != NULL && P->Next->Priority >= q->Priority)
        P = P->Next;

    q->Next = P->Next;
    P->Next = q;

    printf("\r\nNa red se sprema ( %d %d )", q->Element, q->Priority);
}

void PopQueue(Position P)
{
    Position tmp;

    if (P->Next != NULL)
    {
        tmp = P->Next;

        printf("\r\nSa reda se skida %d %d.", tmp->Element, tmp->Priority);

        P->Next = tmp->Next;
        free(tmp);
    }
    else
        printf("\r\nRed je prazan.");
}

void PrintQueue(Position P)
{
    printf("\r\n\r\nU redu se nalaze:\r\n");

    while (P != NULL)
    {
        printf(" ( %d %d )", P->Element, P->Priority);
        P = P->Next;
    }
}