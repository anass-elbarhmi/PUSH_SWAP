/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_display.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:12:41 by moslaoui          #+#    #+#             */
/*   Updated: 2026/12/01 10:20:56 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bench_display(t_stack *a, t_options *opt, float init_disorder)
{
	ft_dprintf(2, "[bench] disorder: %f%%\n", (init_disorder * 100));
	ft_dprintf(2, "[bench] strategy: %s\n",
		algo_printer(opt->strategy, init_disorder));
	ft_dprintf(2, "[bench] total_ops: %d\n", a->op_count[TOTAL_OP]);
	ft_dprintf(2, "[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",
		a->op_count[S_A], a->op_count[S_B], a->op_count[S_S],
		a->op_count[P_A], a->op_count[P_B]);
	ft_dprintf(2, "[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
		a->op_count[R_A], a->op_count[R_B], a->op_count[R_R],
		a->op_count[RR_A], a->op_count[RR_B], a->op_count[RR_R]);
}
