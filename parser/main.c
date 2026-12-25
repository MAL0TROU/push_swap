#include "push_swap.h"

int	main(int ac, char **av)
{
	t_args	args;
	size_t	i;

	ft_init(&args);
	if (!ft_parse_args(ac, av, &args))
	{
		write(STDERR_FILENO, "Error\n", 6);
		free(args.numbers);
		return (1);
	}
	i = 0;
	while (i < args.count)
	{
		printf("%d\n", args.numbers[i]);
		i++;
	}
	printf("strategy = ");
	switch (args.strategy)
	{
		case SIMPLE:
			printf("simple\n");
			break ;
		case MEDIUM:
			printf("medium\n");
			break ;
		case COMPLEX:
			printf("complex\n");
			break ;
		case ADAPTIVE:
			printf("adaptive\n");
			break ;
		case INVALID_STG:
		default:
			printf("invalid\n");
			break ;
	}
	printf("bench = %d", args.bench);
	free(args.numbers);
	return (0);
}

