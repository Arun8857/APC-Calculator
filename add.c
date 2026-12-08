#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    int carry = 0, sum;

    while (tail1 || tail2 || carry)
    {
        sum = carry;
        if (tail1)
        {
            sum += tail1->data;
            tail1 = tail1->prev;
        }
        if (tail2)
        {
            sum += tail2->data;
            tail2 = tail2->prev;
        }
        carry = sum / 10;
        insert_first(headR, tailR, sum % 10);
    }
}
