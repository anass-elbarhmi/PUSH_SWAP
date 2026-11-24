#include "push_swap.h"

//under tesing
void selection_sort(t_stack *a)
{
	int pos;
	int min_pos;
	int max_pos;
	t_stack *b;
	t_node *tmp_node;
	t_node *min_node;
	t_node *max_node;
	int rot_min;
	int rot_max;
	int rot_count;
	
	if (!a || (is_sorted(a) == 1))
		return ;
	b = create_stack();
	if (!b)
		return ;
	while (a->size != 0 && !is_sorted(a))
	{
		pos = 0;
		min_node = a->top;
		max_node = a->top;
		tmp_node = a->top;
		min_pos = 0;
		max_pos = 0;
		while (tmp_node)
		{
			if (tmp_node->value < min_node->value)
			{
				min_node = tmp_node;
				min_pos = pos;
			}
			if (tmp_node->value > max_node->value)
			{
				max_node = tmp_node;
				max_pos = pos;
			}
			
			tmp_node = tmp_node->next;
			pos++;
		}
		if (min_pos < (a->size - min_pos))
		{
			rot_min = min_pos;
		}
		else
			rot_min = (a->size - min_pos);

		if (max_pos < (a->size - max_pos))
		{
			rot_max = max_pos;
		}
		else
			rot_max = a->size - max_pos;
		
		if (rot_min < rot_max)
		{
			while(a->top->value != min_node->value)
			{
				if (min_pos > (a->size / 2))
					rra(a);
				else
					ra(a);
			}
			pb(a, b);
		}
		else
		{
			while(a->top->value != max_node->value)
			{
				if (max_pos > (a->size / 2))
					rra(a);
				else
					ra(a);
			}
			pb(a, b);
			rb(b, a);
		}
			
	}
	while (b->size != 0)
	{
		pa(a, b);
	}
	free_stack(b);
}
