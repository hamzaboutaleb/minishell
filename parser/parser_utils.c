/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.1337.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 20:49:52 by oukhiar           #+#    #+#             */
/*   Updated: 2025/05/16 13:32:34 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

t_parser	*new_parser(t_array *tokens)
{
	t_parser	*parser;

	if (!tokens)
		return (NULL);
	parser = malloc(sizeof(t_parser));
	parser->pos = 0;
	parser->tokens = tokens;
	parser->error = 0;
	return (parser);
}

t_token	*p_peek(t_parser *parser)
{
	if (!parser || parser->pos >= parser->tokens->len)
		return (NULL);
	return (parser->tokens->arr[parser->pos]);
}

t_token	*p_advance(t_parser *parser)
{
	t_token	*current;

	current = p_peek(parser);
	if (!current)
		return (NULL);
	parser->pos++;
	return (current);
}

void	p_consume(t_parser *parser, t_token_type type)
{
	t_token	*current;

	current = p_peek(parser);
	if (!current)
	{
		printf("Unexpected EOF\n");
		parser->error = 1;
		return ;
	}
	if (current->type != type)
	{
		printf("minishell: syntax error near unexpected token `%s'\n",
			current->value);
		parser->error = 1;
		return ;
	}
	p_advance(parser);
}

void	*checkerrortype(t_parser *p, t_token_type type)
{
	if (!p->error)
		p_consume(p, type);
	return (NULL);
}
