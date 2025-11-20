#include <stdio.h>
struct Node
{
    int data;
    struct Node* prev;
    struct Node* next;
};
struct Node* head = NULL;
struct Node* tail = NULL;
void insert_at_end(int data)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    if (head == NULL)
    {
        newNode->prev = NULL;
        head = newNode;
        tail = newNode;
    }
    else
    {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
}
void display_forward(struct Node* start)
{
    struct Node* current = start;
    if (current == NULL)
    {
        printf("List is Empty.\n");
        return;
    }
    while (current != NULL)
    {
        printf("%d <-> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}
void insert_at_beginning(int data)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) return;
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = head;
    if (head != NULL)
    {
        head->prev = newNode;
    }
    else
    {
        tail = newNode;
    }
    head = newNode;
}
void delete_by_value(int value)
{
    struct Node* temp = head;
    while (temp != NULL && temp->data != value)
    {
        temp = temp->next;
    }
    if (temp == NULL)
    {
        printf("Value %d not found.\n", value);
        return;
    }
    if (temp->next != NULL)
    {
        temp->next->prev = temp->prev;
    }
    else
    {
        tail = temp->prev;
    }
    if (temp->prev != NULL)
    {
        temp->prev->next = temp->next;
    }
    else
    {
        head = temp->next;
    }
    free(temp);
    printf("Deleted %d.\n", value);
}
void reverse_list()
{
    struct Node* current = head;
    struct Node* temp = NULL;
    while (current != NULL)
    {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }
    if (temp != NULL)
    {
        tail = head;
        head = temp->prev;
    }
    printf("List reversed.\n");
}
struct Node* merge_lists(struct Node* head1, struct Node* tail1, struct Node* head2)
{
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;
    tail1->next = head2;
    head2->prev = tail1;
    return head1;
}
int find_middle()
{
    if (head == NULL)
    {
        printf("List is empty.\n");
        return -1;
    }
    struct Node* slow = head;
    struct Node* fast = head;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->data;
}
void sort_list()
{
    struct Node *i, *j;
    int temp_data;
    if (head == NULL) return;
    for (i = head; i != NULL; i = i->next)
    {
        for (j = i->next; j != NULL; j = j->next)
        {
            if (i->data > j->data)
            {
                temp_data = i->data;
                i->data = j->data;
                j->data = temp_data;
            }
        }
    }
    printf("List sorted.\n");
}
int detect_loop()
{
    struct Node* slow = head;
    struct Node* fast = head;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            return 1;
        }
    }
    return 0;
}
int sum_of_data()
{
    int sum = 0;
    struct Node* current = head;
    while (current != NULL)
    {
        sum += current->data;
        current = current->next;
    }
    return sum;
}
void print_odd_even()
{
    struct Node* current = head;
    printf("\nOdd data: ");
    while (current != NULL)
    {
        if (current->data % 2 != 0)
        {
            printf("%d ", current->data);
        }
        current = current->next;
    }
    current = head;
    printf("\nEven data: ");
    while (current != NULL)
    {
        if (current->data % 2 == 0)
        {
            printf("%d ", current->data);
        }
        current = current->next;
    }
    printf("\n");
}
int main()
{
    insert_at_end(50);
    insert_at_end(20);
    insert_at_end(80);
    insert_at_end(10);
    insert_at_end(70);
    printf("Initial List (head to tail): ");
    display_forward(head);
    insert_at_beginning(99);
    printf("\nAfter Insert at Beginning (99): ");
    display_forward(head);
    delete_by_value(20);
    printf("After Delete (20): ");
    display_forward(head);
    printf("\nSum of all data: %d\n", sum_of_data());
    print_odd_even();
    printf("\nMiddle element: %d\n", find_middle());
    sort_list();
    printf("After Sorting: ");
    display_forward(head);
    reverse_list();
    printf("After Reversing: ");
    display_forward(head);
    printf("\nLoop detection (Expected No Loop): %s\n", detect_loop() ? "Loop Detected" : "No Loop");
    struct Node* temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    tail->next = head->next->next;
    printf("Loop detection (Expected Loop): %s\n", detect_loop() ? "Loop Detected" : "No Loop");
    head = NULL; tail = NULL;
    insert_at_end(1);
    insert_at_end(2);
    struct Node* head2 = NULL;
    struct Node* tail2 = NULL;
    head2 = (struct Node*)malloc(sizeof(struct Node));
    head2->data = 3;
    head2->prev = NULL;
    head2->next = (struct Node*)malloc(sizeof(struct Node));
    head2->next->data = 4;
    head2->next->prev = head2;
    head2->next->next = NULL;
    tail2 = head2->next;
    printf("\nList 1: "); display_forward(head);
    printf("List 2: "); display_forward(head2);
    head = merge_lists(head, tail, head2);
    tail = tail2;
    printf("After Merging: "); display_forward(head);
    return 0;
}
