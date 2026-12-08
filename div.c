#include "apc.h"

/* Long division: quotient = head1 / head2 (integer division). */
void division(node *head1, node *head2, node **headR, node **tailR)
{
    node *remH = NULL, *remT = NULL;
    node *divT = head2;
    node *newH, *newT;
    int count;

    if (head1 == NULL || head2 == NULL)
        return;

    /* divide by zero is rejected by the caller, guard anyway */
    {
        node *z = head2;
        while (z && z->data == 0)
            z = z->next;
        if (z == NULL)
            return;
    }

    while (divT->next)
        divT = divT->next;

    for (; head1; head1 = head1->next)
    {
        /* bring down the next digit */
        insert_last(&remH, &remT, head1->data);
        remove_pre_zeros(&remH);

        count = 0;
        while (compare_list(remH, head2) != OPERAND2)
        {
            newH = newT = NULL;
            subtraction(remT, divT, &newH, &newT);
            delete_list(&remH, &remT);
            remH = newH;
            remT = newT;
            count++;
        }
        insert_last(headR, tailR, count);
    }

    remove_pre_zeros(headR);
    delete_list(&remH, &remT);
}
