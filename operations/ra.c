/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ra.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 16:05:52 by moslaoui          #+#    #+#             */
/*   Updated: 2026/12/01 10:23:09 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack *a, int silent)
{
	if (!a || a->size < 2)
		return ;
	rotate_stack(a);
	a->op_count[R_A]++;
	a->op_count[TOTAL_OP]++;
	if (!silent)
		ft_printf("ra\n");
}
