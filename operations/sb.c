/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sb.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:34:50 by ael-barh          #+#    #+#             */
/*   Updated: 2026/12/01 10:23:35 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sb(t_stack *b, t_stack *a, int silent)
{
	if (!a || !b || b->size < 2)
		return ;
	swap_stack(b);
	a->op_count[S_B]++;
	a->op_count[TOTAL_OP]++;
	if (!silent)
		ft_printf("sb\n");
}
