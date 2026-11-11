#include "push_swap.h"

void sa(t_stack *a,t_stack *b)
{
	if (!a)
	{
		return ;
	}
	if (a->size < 2)
	{
		return ;
	}
	t_node *tmp;

	tmp = a->top;
	a->top = a->top->next;
	a->top->next = tmp;
}