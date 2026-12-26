#include "push_swap.h"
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
    //printf("\n");
}

int	main(int argc, char **argv)
{
	t_args	args;
	t_stack	a;
	t_stack	b;

	ft_init(&a, &args);
	b.top = NULL;
	b.size = 0;
	if (!ft_parse(argc, argv, &args))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (!ft_to_stack(&args, &a))
	{
		free(args.numbers);
		ft_lstclear(&a);
		return (1);
	}
	print_stack(&a);
	free(args.numbers);
	ft_lst_clear(&a);
	ft_lst_clear(&b);
	return (0);
}
