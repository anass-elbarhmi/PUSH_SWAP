/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_execute.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:26:52 by ael-barh          #+#    #+#             */
/*   Updated: 2026/12/01 10:07:00 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

static int	execute_swap_push(char *line, t_stack *a, t_stack *b)
{
	if (ft_strcmp(line, "sa") == 0)
		sa(a, 1);
	else if (ft_strcmp(line, "sb") == 0)
		sb(b, a, 1);
	else if (ft_strcmp(line, "ss") == 0)
		ss(a, b, 1);
	else if (ft_strcmp(line, "pa") == 0)
		pa(a, b, 1);
	else if (ft_strcmp(line, "pb") == 0)
		pb(a, b, 1);
	else
		return (0);
	return (1);
}

static int	execute_rotate(char *line, t_stack *a, t_stack *b)
{
	if (ft_strcmp(line, "ra") == 0)
	{
		ra(a, 1);
		return (1);
	}
	if (ft_strcmp(line, "rb") == 0)
	{
		rb(b, a, 1);
		return (1);
	}
	if (ft_strcmp(line, "rr") == 0)
	{
		rr(a, b, 1);
		return (1);
	}
	return (0);
}

static int	execute_reverse(char *line, t_stack *a, t_stack *b)
{
	if (ft_strcmp(line, "rra") == 0)
	{
		rra(a, 1);
		return (1);
	}
	if (ft_strcmp(line, "rrb") == 0)
	{
		rrb(b, a, 1);
		return (1);
	}
	if (ft_strcmp(line, "rrr") == 0)
	{
		rrr(a, b, 1);
		return (1);
	}
	return (0);
}

int	checker_execute(char *line, t_stack *a, t_stack *b)
{
	if (execute_swap_push(line, a, b))
		return (1);
	if (execute_rotate(line, a, b))
		return (1);
	if (execute_reverse(line, a, b))
		return (1);
	return (0);
}
