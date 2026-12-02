/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new_stack.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:34:50 by ael-barh          #+#    #+#             */
/*   Updated: 2026/12/01 10:24:07 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*create_stack(void)
{
	t_stack	*stack;
	int		i;

	i = 0;
	stack = (t_stack *)malloc(sizeof(t_stack));
	if (!stack)
	{
		return (NULL);
	}
	stack->top = NULL;
	stack->size = 0;
	while (i < 12)
	{
		stack->op_count[i] = 0;
		i++;
	}
	return (stack);
}
