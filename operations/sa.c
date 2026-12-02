/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sa.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 15:06:53 by moslaoui          #+#    #+#             */
/*   Updated: 2026/12/01 10:23:32 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_stack *a, int silent)
{
	if (!a || a->size < 2)
		return ;
	swap_stack(a);
	a->op_count[S_A]++;
	a->op_count[TOTAL_OP]++;
	if (!silent)
		ft_printf("sa\n");
}
