#include <stdlib.h>
#include <stdio.h>

typedef struct s_stack
{
	int x;
	struct s_stack *next;

}	t_stack;	

t_stack *create_stack(t_stack *s,int val)
{
	if (!s)
		return NULL;
	s = (t_stack *)malloc(sizeof(t_stack));
	if (!s)
	{
		return NULL;
	}
	s->x = val;
	s->next = NULL;
	return s;
}
void push(t_stack **s, int val)
{
	if (!s)
		return NULL;
	t_stack *new;
	new = (t_stack *)malloc(sizeof(t_stack));
	if (!new)
		return NULL;
	new->x = val;
	new->next = *s;
	*s = new;
}
int pop(t_stack **s)
{
	if (!s)
		return NULL;
	t_stack *tmp;
	tmp = *s;
	*s = (*s)->next;
	return tmp->x;

}
	
