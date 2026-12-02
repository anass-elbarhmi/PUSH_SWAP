/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:26:52 by ael-barh          #+#    #+#             */
/*   Updated: 2026/12/01 10:22:28 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;

	b = create_stack();
	if (!b || argc < 2)
		return (0);
	a = checker_parse(argc, argv);
	if (!a)
	{
		ft_dprintf(2, "Error\n");
		return (1);
	}
	if (!checker_read(a, b))
		write(2, "Error\n", 6);
	else if (is_sorted(a) && b->size == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_stack(a);
	free_stack(b);
	return (0);
}
