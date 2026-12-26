#include "push_swap.h"
#include <stdio.h>

#include <stdio.h>
#include <stddef.h>

void    print_stack(t_stack *stack)
{
    t_node  *current;
    size_t  i;

    //if (!stack || !stack->top)
    //{
    //    printf("Stack is empty\n");
    //    return ;
    //}

    current = stack->top;
    i = 0;
    while (i < stack->size)
    {
        printf("[%d]", current->val);
        if (i < stack->size - 1)
            printf(" <-> ");
        current = current->next;
        i++;
    }
    printf("\n");
}

int	main(int ac, char **av)
{
	t_stack	stack_a;
	t_args	args;

	ft_init(&stack_a, &args);
	if (!ft_parse_args(ac, av, &args))
	{
		write(STDERR_FILENO, "Error\n", 6);
		free(args.numbers);
		return (1);
	}
	if (!ft_to_stack(&args, &stack_a))
	{
		ft_lstclear(&stack_a);
		free(args.numbers);
		return (1);
	}
	print_stack(&stack_a);
	ft_lst_clear(&stack_a);
	free(args.numbers);
	return (0);
}
