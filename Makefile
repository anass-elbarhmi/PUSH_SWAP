NAME = push_swap
BONUS_NAME = checker

CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

COMMON_SRCS = algorithms/is_sorted.c \
		parsing/has_duplicate.c \
		parsing/parse_argument.c \
		parsing/parse_integer.c \
		operations/sa.c \
		operations/sb.c \
		operations/ss.c \
		operations/pa.c \
		operations/pb.c \
		operations/ra.c \
		operations/rb.c \
		operations/rr.c \
		operations/rra.c \
		operations/rrb.c \
		operations/rrr.c \
		operations/swap_stack.c \
		operations/rotate_stack.c \
		operations/reverse_rotate_stack.c \
		stack_node/add_node_back.c \
		stack_node/add_node_front.c \
		stack_node/bfr_last.c \
		stack_node/free_stack.c \
		stack_node/last_node.c \
		stack_node/new_node.c \
		stack_node/new_stack.c \
		error_handling/ft_count_words.c \
		error_handling/ft_free.c \
		error_handling/ft_split.c \
		error_handling/ft_strcmp.c \
		ft_printf/ft_print_char.c \
		ft_printf/ft_print_digit.c \
		ft_printf/ft_print_hexa.c \
		ft_printf/ft_print_point.c \
		ft_printf/ft_print_sign.c \
		ft_printf/ft_print_string.c \
		ft_printf/ft_print_uns_digit.c \
		ft_printf/ft_printf.c \
		ft_printf/ft_print_float.c

PUSH_SRCS = main.c \
		algorithms/disorder.c \
		algorithms/algo_selector.c \
		algorithms/algo_printer.c \
		algorithms/simple_sort.c \
		algorithms/medium_sort.c \
		algorithms/complex_sort.c \
		parsing/parse_to_stack.c \
		error_handling/ft_sqrt.c \
		Benchmark/bench_display.c

BONUS_SRCS = bonus/checker.c \
		bonus/checker_read.c \
		bonus/checker_execute.c \
		bonus/checker_parse.c

COMMON_OBJS = $(COMMON_SRCS:.c=.o)
PUSH_OBJS = $(PUSH_SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(COMMON_OBJS) $(PUSH_OBJS)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(PUSH_OBJS) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(COMMON_OBJS) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(BONUS_OBJS) -o $(BONUS_NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -I. -c $< -o $@

$(BONUS_OBJS): bonus/checker.h

clean:
	$(RM) $(COMMON_OBJS) $(PUSH_OBJS) $(BONUS_OBJS)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
