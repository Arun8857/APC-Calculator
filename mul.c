#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    int len1 = 0, len2 = 0, i, j, k;
    node *t;
    int *a, *b, *res;

    for (t = tail1; t; t = t->prev) len1++;
    for (t = tail2; t; t = t->prev) len2++;
    if (len1 == 0 || len2 == 0)
        return;

    a = malloc(len1 * sizeof(int));
    b = malloc(len2 * sizeof(int));
    res = calloc(len1 + len2, sizeof(int));
    if (!a || !b || !res)
    {
        free(a); free(b); free(res);
        return;
    }

    /* digits stored least significant first */
    for (i = 0, t = tail1; t; t = t->prev) a[i++] = t->data;
    for (i = 0, t = tail2; t; t = t->prev) b[i++] = t->data;

    for (i = 0; i < len1; i++)
    {
        int carry = 0;
        for (j = 0; j < len2; j++)
        {
            int cur = res[i + j] + a[i] * b[j] + carry;
            res[i + j] = cur % 10;
            carry = cur / 10;
        }
        for (k = i + len2; carry; k++)
        {
            int cur = res[k] + carry;
            res[k] = cur % 10;
            carry = cur / 10;
        }
    }

    for (i = 0; i < len1 + len2; i++)
        insert_first(headR, tailR, res[i]);

    remove_pre_zeros(headR);
    free(a); free(b); free(res);
}
