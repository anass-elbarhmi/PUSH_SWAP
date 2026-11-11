#include <stdlib.h>
#include <stdio.h>

//* tryin the implement stack data strcutures

typedef struct s_node
{
	int value;
	struct s_node *next;
}	t_node;

typedef struct s_stack
{
	t_node *top;
	int size;
}	t_stack;

t_stack *create_stack(int val)
{
	t_stack *stack;
	t_node *node;

	node = create_node(val);
	if (!node)
	{
		return NULL;
	}
	stack->top = node;
	stack->size = 1;
	return stack;
}
t_node	*create_node(int val)
{
	t_node	*node;

	node = (t_node *)malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = val;
	node->next = NULL;
	return (node);
}
void *add_front(t_stack *stack, t_node *new_node)
{
	if (!stack || !new_node)
	{
		return NULL;
	}
	new_node->next = stack->top;
	stack->top = new_node;
	stack->size++;

}
void *add_back(t_stack *stack, t_node *new_node)
{
	t_node *tmp; 

	if (!stack || !new_node)
	{
		return NULL;
	}
	tmp = stack->top;
	while (tmp->next)
	{
		tmp = tmp->next;
	}
	tmp->next = new_node;
	stack->size++;
	
}
void	free_stack(t_stack *stack)
{
	t_node	*tmp;
	t_stack *init_stack;

	init_stack = stack;
	if (!stack)
		return ;
	while (stack->top)
	{
		tmp = (stack->top)->next;
		free(stack->top);
		stack->top = tmp;
	}
	free(init_stack);
}

//! trying to undestand stack here 

//typedef struct s_stack
//{
//	int x;
//	struct s_stack *next;

//}	t_stack;	

//t_stack *create_stack(t_stack *s,int val)
//{
//	if (!s)
//		return NULL;
//	s = (t_stack *)malloc(sizeof(t_stack));
//	if (!s)
//	{
//		return NULL;
//	}
//	s->x = val;
//	s->next = NULL;
//	return s;
//}
//void push(t_stack **s, int val)
//{
//	if (!s)
//		return NULL;
//	t_stack *new;
//	new = (t_stack *)malloc(sizeof(t_stack));
//	if (!new)
//		return NULL;
//	new->x = val;
//	new->next = *s;
//	*s = new;
//}
//int pop(t_stack **s)
//{
//	if (!s)
//		return NULL;
//	t_stack *tmp;
//	tmp = *s;
//	*s = (*s)->next;
//	return tmp->x;

//}
	
