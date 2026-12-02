/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_printer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moslaoui <moslaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:41:37 by moslaoui          #+#    #+#             */
/*   Updated: 2026/12/01 10:07:00 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	*algo_printer(int selection, float disorder)
{
	if (selection == SIMPLE)
		return ("Simple / O(n^2)");
	if (selection == MEDIUM)
		return ("Medium / O(n√n)");
	if (selection == COMPLEX)
		return ("Complex / O(nlogn)");
	if (selection == ADAPTIVE)
	{
		if (disorder < 0.2)
			return ("Adaptive / O(n^2)");
		else if (disorder < 0.5)
			return ("Adaptive /  O(n√n)");
		else
			return ("Adaptive / O(nlogn)");
	}
	if (disorder < 0.2)
		return ("Adaptive / O(n^2)");
	else if (disorder < 0.5)
		return ("Adaptive /  O(n√n)");
	else
		return ("Adaptive / O(nlogn)");
}
