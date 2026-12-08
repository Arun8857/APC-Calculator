#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
    int negative = 0;

    // Validation
    if (cla_validation(argc, argv) == FAILURE)
        return 1;

    // Create 2 lists of operands
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);

    // Remove pre zeros
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    char oper = argv[2][0];

    switch(oper)
    {
	case '+':
	    addition(tail1, tail2, &headR, &tailR);
	    break;

	case '-':
	    if (compare_list(head1, head2) == OPERAND2)
		negative = 1;
	    subtraction(tail1, tail2, &headR, &tailR);
	    break;

	case 'x':
	case 'X':
	    multiplication(tail1, tail2, &headR, &tailR);
	    break;

	case '/':
	    if (head2->data == 0)
	    {
		printf("Error: division by zero\n");
		delete_list(&head1, &tail1);
		delete_list(&head2, &tail2);
		return 1;
	    }
	    division(head1, head2, &headR, &tailR);
	    break;

	default:
	    printf("Invalid operator\n");
    }

    // Print result
    if (headR)
    {
	printf("Result: ");
	if (negative && !(headR->data == 0 && headR->next == NULL))
	    printf("-");
	print_list(headR);
    }

    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);
    return 0;
}
