/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 15:13:56 by moslaoui          #+#    #+#             */
/*   Updated: 2026/12/02 14:43:18 by ael-barh         ###   ########.fr       */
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

static void	push_chunks(t_stack *a, t_stack *b, int chunk_size)
{
	int	pushed;

	pushed = 0;
	while (a->size > 0)
	{
		if (a->top->index <= pushed)
		{
			pb(a, b, 0);
			if (b->size > 1)
				rb(b, a, 0);
			pushed++;
		}
		else if (a->top->index <= pushed + chunk_size)
		{
			pb(a, b, 0);
			pushed++;
		}
		else
			ra(a, 0);
	}
}

static int	find_position(t_stack *b)
{
	t_node	*node;
	int		pos;
	int		max_pos;
	int		max_index;

	node = b->top;
	pos = 0;
	max_pos = 0;
	max_index = node->index;
	while (node)
	{
		if (node->index > max_index)
		{
			max_index = node->index;
			max_pos = pos;
		}
		pos++;
		node = node->next;
	}
	return (max_pos);
}

static void	push_back(t_stack *a, t_stack *b)
{
	int	pos;
	int	b_size;

	while (b->size > 0)
	{
		pos = find_position(b);
		b_size = b->size;
		if (pos <= b_size / 2)
		{
			while (pos > 0)
			{
				rb(b, a, 0);
				pos--;
			}
		}
		else
		{
			while (pos < b->size)
			{
				rrb(b, a, 0);
				pos++;
			}
		}
		pa(a, b, 0);
	}
}

void	chunk_sort(t_stack *a, size_t digit_nb)
{
	int		chunk_size;
	t_stack	*b;

	if (digit_nb < 2 || is_sorted(a))
		return ;
	b = create_stack();
	if (!b)
		return ;
	chunk_size = (ft_sqrt(digit_nb) * 14) / 10;
	assign_index(a);
	push_chunks(a, b, chunk_size);
	push_back(a, b);
	free_stack(b);
}
