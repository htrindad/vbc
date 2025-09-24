#include <stdio.h>
#include <malloc.h>
#include <ctype.h>

typedef struct node {
    enum {
        ADD,
        MULTI,
        VAL
    }   type;
    int val;
    struct node *l;
    struct node *r;
}   node;

node *parse_value(char **s);
node *parse_mult(char **s);
node *parse_expr_r(char **s);

node    *new_node(node n)
{
    node *ret = calloc(1, sizeof(n));
    if (!ret)
        return (NULL);
    *ret = n;
    return (ret);
}

void    destroy_tree(node *n)
{
    if (!n)
        return ;
    if (n->type != VAL)
    {
        destroy_tree(n->l);
        destroy_tree(n->r);
    }
    free(n);
}

void    unexpected(char c)
{
    if (c)
        printf("Unexpected token '%c'\n", c);
    else
        printf("Unexpected end of file\n");
}

int accept(char **s, char c)
{
    if (**s)
    {
        (*s)++;
        return (1);
    }
    return (0);
}

int expect(char **s, char c)
{
    if (accept(s, c))
        return (1);
    unexpected(**s);
    return (0);
}

node *parse_value(char **s)
{
	if (isdigit(**s))
	{
		node n = {VAL, **s - 48, NULL, NULL};
		(*s)++;
		return new_node(n);
	}
	if (accept(s, '('))
	{
		node *left = parse_expr_r(s);
		if (left == NULL)
			return NULL;
		if (!expect(s, ')'))
			return (destroy_tree(left), NULL);
	}
	unexpected(**s);
	return NULL;
}

node *parse_mult(char **s)
{
	node *left = parse_value(s);

	if (!left)
		return NULL;
	if (accept(s, '*'))
	{
		node *right = parse_value(s);
		if (right == NULL)
			return (destroy_tree(left), NULL);
		node n = {MULTI, 0, left, right};
		left = new_node(n);
		if (left == NULL)
			return (destroy_tree(left), NULL);
	}
	return left;
}

node *parse_expr_r(char **s)
{
	node *left = parse_mult(s);

	if (!left)
		return NULL;
	if (accept(s, '+'))
	{
		node *right = parse_mult(s);
		if (right == NULL)
			return (destroy_tree(left), NULL);
		node n = {ADD, 0, left, right};
		left = new_node(n);
		if (left == NULL)
			return (destroy_tree(left), NULL);
	}
	return left;
}

node    *parse_expr(char *s)
{
	node *ret = parse_value(&s);
    if (*s) 
    {
        destroy_tree(ret);
        return (NULL);
    }
    return (ret);
}

int eval_tree(node *tree)
{
    switch (tree->type)
    {
        case ADD:
            return (eval_tree(tree->l) + eval_tree(tree->r));
        case MULTI:
            return (eval_tree(tree->l) * eval_tree(tree->r));
        case VAL:
            return (tree->val);
    }
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (1);
    node *tree = parse_expr(argv[1]);
    if (!tree)
        return (1);
    printf("%d\n", eval_tree(tree));
    destroy_tree(tree);
}
