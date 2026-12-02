/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:26:52 by ael-barh          #+#    #+#             */
/*   Updated: 2026/12/01 10:25:19 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_H
# define CHECKER_H

# include "push_swap.h"

t_stack	*checker_parse(int argc, char **argv);
int		checker_read(t_stack *a, t_stack *b);
int		checker_execute(char *line, t_stack *a, t_stack *b);

#endif
