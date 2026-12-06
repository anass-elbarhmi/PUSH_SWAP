/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_float.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 18:45:37 by moslaoui          #+#    #+#             */
/*   Updated: 2026/12/04 09:48:52 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_print_float(double f, int fd)
{
	int	n;
	int	count1;
	int	count2;
	int	count3;

	count1 = 0;
	count2 = 0;
	count3 = 0;
	if (f < 0)
	{
		write(fd, "-", 1);
		f = -f;
	}
	n = (int)(f * 100 + 0.5);
	count1 += ft_print_digit(n / 100, fd);
	if (write(fd, ".", 1) == -1)
		return (-1);
	count1 += 1;
	count2 += ft_print_digit(n / 10 % 10, fd);
	count3 += ft_print_digit(n % 10, fd);
	return (count1 + count2 + count3);
}
