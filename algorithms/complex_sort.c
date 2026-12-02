/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:34:50 by ael-barh          #+#    #+#             */
/*   Updated: 2026/12/01 10:07:00 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	assign_index(t_stack *stack)
{
	t_node	*current;
	t_node	*others;

	current = stack->top;
	while (current)
	{
		current->index = 0;
		others = stack->top;
		while (others)
		{
			if (current->value > others->value)
				current->index++;
			others = others->next;
		}
		current = current->next;
	}
}

static void	execute_passes(t_stack *a, t_stack *b, int size, int max_bits)
{
	int	i;
	int	j;

	i = 0;
	while (i < max_bits)
	{
		j = 0;
		while (j < size)
		{
			if (((a->top->index >> i) & 1) == 1)
				ra(a, 0);
			else
				pb(a, b, 0);
			j++;
		}
		while (b->size > 0)
			pa(a, b, 0);
		i++;
	}
}

void	radix_sort(t_stack *a)
{
	t_stack	*b;
	int		size;
	int		max_bits;

	if (!a || a->size < 2 || is_sorted(a))
		return ;
	b = create_stack();
	if (!b)
		return ;
	assign_index(a);
	size = a->size;
	max_bits = 0;
	while (((size - 1) >> max_bits) != 0)
		max_bits++;
	execute_passes(a, b, size, max_bits);
	free_stack(b);
}
