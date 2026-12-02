/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-barh <ael-barh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 17:22:06 by ael-barh          #+#    #+#             */
/*   Updated: 2026/12/01 10:16:41 by ael-barh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include <stdarg.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
	int		op_count[12];
}	t_stack;

typedef enum e_operations
{
	P_A,
	P_B,
	S_A,
	S_B,
	S_S,
	R_A,
	R_B,
	R_R,
	RR_A,
	RR_B,
	RR_R,
	TOTAL_OP
}	t_operations;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef struct s_options
{
	t_strategy	strategy;
	int			bench;
}	t_options;

/* STACK FUNCTIONS */
t_stack	*create_stack(void);
t_node	*create_node(int val);
t_node	*stack_last(t_stack *stack);
t_node	*bfr_last(t_stack *stack);
void	add_front(t_stack *stack, t_node *new_node);
void	add_back(t_stack *stack, t_node *new_node);
void	free_stack(t_stack *stack);

/* FT_PRINTF FUNCTIONS */
int		ft_print_char(char c, int fd);
int		ft_print_hexa(unsigned long hex, char conversion, int fd);
int		ft_print_point(void *p, int fd);
int		ft_print_sign(int fd);
int		ft_print_string(char *str, int fd);
int		ft_print_digit(int nb, int fd);
int		ft_print_float(double f, int fd);
int		ft_print_uns_digit(unsigned int nb, int fd);
int		ft_printf(const char *format, ...);
int		ft_dprintf(int fd, const char *format, ...);

/* OPERATIONS */
void	reverse_rotate_stack(t_stack *stack);
void	rotate_stack(t_stack *stack);
void	swap_stack(t_stack *stack);
void	pa(t_stack *a, t_stack *b, int silent);
void	pb(t_stack *a, t_stack *b, int silent);
void	sa(t_stack *a, int silent);
void	sb(t_stack *b, t_stack *a, int silent);
void	ss(t_stack *a, t_stack *b, int silent);
void	ra(t_stack *a, int silent);
void	rb(t_stack *b, t_stack *a, int silent);
void	rr(t_stack *a, t_stack *b, int silent);
void	rra(t_stack *a, int silent);
void	rrb(t_stack *b, t_stack *a, int silent);
void	rrr(t_stack *a, t_stack *b, int silent);

/* PARSING */
t_stack	*parse_to_stack(int argc, char **argv, t_options *options);
int		parse_argument(char *arg, t_stack *stack, int *val);
int		parse_integer(char *arg, int *value);
int		has_duplicate(t_stack *stack, int value);

/* HELPERS */
size_t	ft_count_words(char const *s, char sep);
size_t	ft_sqrt(size_t n);
char	**ft_split(char const *s, char sep);
char	**ft_free(char **p, size_t i);
int		ft_strcmp(const char *s1, const char *s2);

/* DISORDER */
float	disorder(t_stack *stack);

/* ALGORITHMS */
char	*algo_printer(int selection, float disorder);
void	algo_selector(int selection, t_stack *a, float disorder);
void	selection_sort(t_stack *stack);
void	chunk_sort(t_stack *a, size_t digit_nb);
void	radix_sort(t_stack *a);
int		is_sorted(t_stack *stack);

/* BENCH */
void	bench_display(t_stack *a, t_options *opt, float init_disorder);

#endif
