#include "apc.h"

/* Computes |num1 - num2|. The caller prints the '-' sign when num1 < num2. */
void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *head1 = tail1, *head2 = tail2, *temp;
    int borrow = 0, diff;

    /* find heads so the two magnitudes can be compared */
    while (head1 && head1->prev)
        head1 = head1->prev;
    while (head2 && head2->prev)
        head2 = head2->prev;

    /* make tail1 point at the larger number */
    if (compare_list(head1, head2) == OPERAND2)
    {
        temp = tail1;
        tail1 = tail2;
        tail2 = temp;
    }

    while (tail1)
    {
        diff = tail1->data - borrow;
        if (tail2)
        {
            diff -= tail2->data;
            tail2 = tail2->prev;
        }
        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        insert_first(headR, tailR, diff);
        tail1 = tail1->prev;
    }

    remove_pre_zeros(headR);
}
