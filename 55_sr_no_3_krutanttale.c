#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *arr;
    int *top;
    int *next;
    int S;
    int K;
    int free_slot;
} KStacks;

KStacks* createKStacks(int K, int S)
{
    KStacks* ks=(KStacks*)malloc(sizeof(KStacks));
    ks->K=K;
    ks->S=S;
    ks->arr=(int*)malloc(S*sizeof(int));
    ks->top=(int*)malloc(K*sizeof(int));
    ks->next=(int*)malloc(S*sizeof(int));

    for (int i=0;i<K;i++)
    {
        ks->top[i]=-1;
    }
    for (int i=0;i<S-1;i++)
    {
        ks->next[i]=i+1;
    }
    ks->next[S-1]=-1;

    ks->free_slot=0;
    return ks;
}

int isFull(KStacks* ks)
{
    return ks->free_slot==-1;
}
int isEmpty(KStacks* ks, int stackNum)
{
    return ks->top[stackNum]==-1;
}

void push(KStacks* ks, int item, int stackNum)
{
    if (isFull(ks))
    {
        printf("Stack Overflow!\n");
        return;
    }

    int index=ks->free_slot;
    ks->free_slot=ks->next[index];
    ks->arr[index]=item;
    ks->next[index]=ks->top[stackNum];
    ks->top[stackNum]=index;
    printf("Pushed %d onto Stack %d (index %d)\n", item, stackNum, index);
}

int pop(KStacks* ks, int stackNum)
{
    if (isEmpty(ks, stackNum))
    {
        printf("Stack %d Underflow!\n", stackNum);
        return -1;
    }
    int index = ks->top[stackNum];
    ks->top[stackNum] = ks->next[index];
    ks->next[index] = ks->free_slot;
    ks->free_slot = index;
    printf("Popped %d from Stack %d (index %d)\n", ks->arr[index], stackNum, index);
    return ks->arr[index];
}
void freeKStacks(KStacks* ks)
{
    if (ks)
    {
        free(ks->arr);
        free(ks->top);
        free(ks->next);
        free(ks);
    }
}
int main()
{
    int K = 3;
    int S = 10;
    KStacks* ks = createKStacks(K,S);
    push(ks, 10, 0);
    push(ks, 20, 1);
    push(ks, 30, 2);
    push(ks, 11, 0);
    push(ks, 21, 1);
    push(ks, 31, 2);
    pop(ks, 0);
    pop(ks, 1);
    pop(ks, 2);
    push(ks, 12, 0);
    push(ks, 22, 1);
    pop(ks, 0);
    pop(ks, 1);
    pop(ks, 2);
    freeKStacks(ks);
    return 0;
}
