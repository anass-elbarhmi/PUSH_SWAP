/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pb.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:34:50 by ael-barh          #+#    #+#             */
/*   Updated: 2026/12/01 10:23:06 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pb(t_stack *a, t_stack *b, int silent)
{
	t_node	*tmp;

	if (!a || !b || (a->size == 0))
		return ;
	tmp = a->top;
	a->top = a->top->next;
	add_front(b, tmp);
	a->size--;
	a->op_count[P_B]++;
	a->op_count[TOTAL_OP]++;
	if (!silent)
		ft_printf("pb\n");
}
