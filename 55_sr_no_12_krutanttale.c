#include <stdio.h>
struct Node
{
    int data;
    struct Node* next;
};
struct Node* head = NULL;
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
        head = newNode;
    }
    else
    {
        struct Node* temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}
void display(struct Node* start)
{
    struct Node* current = start;
    if (current == NULL)
    {
        printf("List is Empty.\n");
        return;
    }
    while (current != NULL)
    {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}
void insert_at_beginning(int data)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) return;
    newNode->data = data;
    newNode->next = head;
    head = newNode;
}
void delete_by_value(int value)
{
    struct Node* temp = head;
    struct Node* prev = NULL;
    if (temp != NULL && temp->data == value)
    {
        head = temp->next;
        free(temp);
        printf("Deleted %d.\n", value);
        return;
    }
    while (temp != NULL && temp->data != value)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
    {
        printf("Value %d not found.\n", value);
        return;
    }
    prev->next = temp->next;
    free(temp);
    printf("Deleted %d.\n", value);
}
void reverse_list()
{
    struct Node* prev = NULL;
    struct Node* current = head;
    struct Node* next = NULL;
    while (current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    head = prev;
    printf("List reversed.\n");
}
struct Node* merge_lists(struct Node* list1, struct Node* list2)
{
    if (list1 == NULL) return list2;
    if (list2 == NULL) return list1;
    struct Node* current = list1;
    while (current->next != NULL)
    {
        current = current->next;
    }
    current->next = list2;
    return list1;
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
    while (current != NULL) {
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
    struct Node* head2 = NULL;
    insert_at_end(50);
    insert_at_end(20);
    insert_at_end(80);
    insert_at_end(10);
    insert_at_end(70);
    printf("Initial List: ");
    display(head);
    insert_at_beginning(99);
    printf("\nAfter Insert at Beginning (99): ");
    display(head);
    delete_by_value(20);
    printf("After Delete (20): ");
    display(head);
    printf("\nSum of all data: %d\n", sum_of_data());
    print_odd_even();
    printf("\nMiddle element: %d\n", find_middle());
    sort_list();
    printf("After Sorting: ");
    display(head);
    reverse_list();
    printf("After Reversing: ");
    display(head);
    printf("\nLoop detection (Expected No Loop): %s\n", detect_loop() ? "Loop Detected" : "No Loop");
    struct Node* temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = head->next->next;
    printf("Loop detection (Expected Loop): %s\n", detect_loop() ? "Loop Detected" : "No Loop");
    head = NULL;
    insert_at_end(1);
    insert_at_end(2);
    head2 = (struct Node*)malloc(sizeof(struct Node));
    head2->data = 3;
    head2->next = (struct Node*)malloc(sizeof(struct Node));
    head2->next->data = 4;
    head2->next->next = NULL;
    printf("\nList 1: "); display(head);
    printf("List 2: "); display(head2);
    head = merge_lists(head, head2);
    printf("After Merging: "); display(head);
    return 0;
}
