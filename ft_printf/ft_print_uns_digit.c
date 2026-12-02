/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_uns_digit.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moslaoui <moslaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:47:27 by moslaoui          #+#    #+#             */
/*   Updated: 2026/12/01 10:07:00 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_print_uns_digit(unsigned int nb, int fd)
{
	int				count;
	unsigned int	div;

	count = 0;
	div = 1;
	while (nb / div >= 10)
		div *= 10;
	while (div > 0)
	{
		if (ft_print_char((nb / div) % 10 + '0', fd) == -1)
			return (-1);
		div /= 10;
		count += 1;
	}
	return (count);
}
