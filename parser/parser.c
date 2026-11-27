/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 18:19:32 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/08 12:38:52 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./parser.h"

t_ast_node	*command(t_parser *p)
{
	t_token		*tok;
	t_ast_node	*node;

	tok = p_peek(p);
	node = NULL;
	if (tok && tok->type == STRING)
	{
		node = node_command(p_advance(p)->value, tok->flag_expand);
		while (p_peek(p) && p_peek(p)->type == STRING)
		{
			array_push(node->data.command->flag_exp_args,
				((void *)&p_peek(p)->flag_expand));
			array_push(node->data.command->args, p_advance(p)->value);
		}
		if (p_peek(p) && (p_peek(p)->type == LPAREN))
			return (p_consume(p, STRING), free_node(node), NULL);
	}
	else if (tok && tok->type == LPAREN)
		node = p_subshell(p);
	if (p_peek(p) && (p_peek(p)->type == LESS || p_peek(p)->type == GREATER
			|| p_peek(p)->type == APPEND || p_peek(p)->type == HERE_DOC))
		return (p_redirection(node, p));
	return (node);
}

t_ast_node	*p_subshell(t_parser *p)
{
	t_ast_node	*inner;
	t_ast_node	*node;

	p_consume(p, LPAREN);
	inner = p_and_or(p);
	if (!inner)
		return (NULL);
	p_consume(p, RPAREN);
	if (p->error)
	{
		free_node(inner);
		return (NULL);
	}
	if (p_peek(p) && p_peek(p)->type == STRING)
	{
		free_node(inner);
		printf("minishell: syntax error near unexpected token `%s'\n",
			p_peek(p)->value);
		p->error = 1;
		return (NULL);
	}
	node = node_subshell(inner);
	return (node);
}

t_ast_node	*p_pipe(t_parser *p)
{
	t_ast_node	*left;
	t_ast_node	*right;
	t_token		*tok;

	left = command(p);
	if (!left)
		return (checkerrortype(p, STRING));
	tok = p_peek(p);
	if (tok && tok->type == PIPE)
	{
		p_advance(p);
		right = p_pipe(p);
		if (!right)
		{
			checkerrortype(p, STRING);
			if (left)
				free_node(left);
			return (NULL);
		}
		return (node_pipe(left, right));
	}
	return (left);
}

t_ast_node	*p_and_or(t_parser *p)
{
	t_ast_node	*left;
	t_token		*tok;
	t_ast_node	*right;

	left = p_pipe(p);
	if (!left)
		return (checkerrortype(p, STRING));
	while (1)
	{
		tok = p_peek(p);
		if (!tok || (tok->type != OR && tok->type != AND))
			break ;
		p_advance(p);
		right = p_pipe(p);
		if (!right || !left)
		{
			checkerrortype(p, STRING);
			return (NULL);
			free_node(left); 
			free_node(right);
		}
		if (tok->type == OR)
			left = node_or(left, right);
		else if (tok->type == AND)
			left = node_and(left, right);
	}
	return (left);
}

t_ast_node	*parse(t_parser *parser)
{
	return (p_and_or(parser));
}