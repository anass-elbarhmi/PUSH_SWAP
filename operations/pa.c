/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 10:45:04 by moslaoui          #+#    #+#             */
/*   Updated: 2026/12/01 10:23:02 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_stack *a, t_stack *b, int silent)
{
	t_node	*tmp;

	if (!a || !b || (b->size == 0))
		return ;
	tmp = b->top;
	b->top = b->top->next;
	add_front(a, tmp);
	b->size--;
	a->op_count[P_A]++;
	a->op_count[TOTAL_OP]++;
	if (!silent)
		ft_printf("pa\n");
}
