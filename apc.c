#include "apc.h"

// Function definitions

/* Validate command line: ./a.out <num1> <operator> <num2> */
int cla_validation(int argc, char *argv[])
{
    int i;

    if (argc != 4)
    {
        printf("Usage: %s <operand1> <operator> <operand2>\n", argv[0]);
        printf("Operators: + - x /\n");
        return FAILURE;
    }

    /* operands must be non-empty and made only of digits */
    for (i = 1; i <= 3; i += 2)
    {
        int j;
        if (argv[i][0] == '\0')
        {
            printf("Error: operand %d is empty\n", i == 1 ? 1 : 2);
            return FAILURE;
        }
        for (j = 0; argv[i][j]; j++)
        {
            if (argv[i][j] < '0' || argv[i][j] > '9')
            {
                printf("Error: operand %d must contain digits only\n", i == 1 ? 1 : 2);
                return FAILURE;
            }
        }
    }

    /* operator must be a single valid character */
    if (argv[2][1] != '\0' || strchr("+-xX/", argv[2][0]) == NULL)
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    return SUCCESS;
}

/* Build a doubly linked list, one digit per node */
void create_list(char *opr, node **head, node **tail)
{
    int i;
    for (i = 0; opr[i]; i++)
        insert_last(head, tail, opr[i] - '0');
}

int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
        *tail = new;
    else
        (*head)->prev = new;
    *head = new;
    return SUCCESS;
}

int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail == NULL)
        *head = new;
    else
        (*tail)->next = new;
    *tail = new;
    return SUCCESS;
}

int delete_list(node **head, node **tail)
{
    node *temp;

    if (*head == NULL)
        return FAILURE;

    while (*head)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *tail = NULL;
    return SUCCESS;
}

void print_list(node *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}

int list_len(node *head)
{
    int len = 0;
    while (head)
    {
        len++;
        head = head->next;
    }
    return len;
}

/* Remove leading zeros, but keep a single 0 for the number zero */
void remove_pre_zeros(node **head)
{
    node *temp;

    while (*head && (*head)->data == 0 && (*head)->next != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

/* Returns SAME if equal, OPERAND1 if list1 is bigger, OPERAND2 if list2 is bigger */
int compare_list(node *head1, node *head2)
{
    int len1, len2;

    /* ignore leading zeros without modifying the lists */
    while (head1 && head1->data == 0 && head1->next)
        head1 = head1->next;
    while (head2 && head2->data == 0 && head2->next)
        head2 = head2->next;

    len1 = list_len(head1);
    len2 = list_len(head2);

    if (len1 > len2)
        return OPERAND1;
    if (len1 < len2)
        return OPERAND2;

    while (head1 && head2)
    {
        if (head1->data > head2->data)
            return OPERAND1;
        if (head1->data < head2->data)
            return OPERAND2;
        head1 = head1->next;
        head2 = head2->next;
    }
    return SAME;
}
