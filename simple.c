#include "push_swap.h"

void	simple_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	t_node	*curr;
	int	i;
	int	min;
	int	pos;
	int	rot;

	if (!a->top || a->size < 2)
		return ;
	while (a->size > 0)
	{
		i = 0;
		pos = 0;
		curr = a->top;
		min = a->top->val;
		while (i < a->size)
		{
			if (curr->val < min)
			{
				pos = i;
				min = curr->val;
			}
			i++;
			curr = curr->next;
		}
		rot = a->size - pos;
		if (pos < a->size / 2)
			while (pos--)
				ra(a, ops);
		else
			while (rot--)
				rra(a, ops);
		pb(b, a, ops);
		pos = 0;
	}
	while (b->size > 0)
		pa(a, b ,ops);
}
