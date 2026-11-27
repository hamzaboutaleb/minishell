/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 10:22:40 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/16 15:42:50 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./tokenizer.h"

void	handle_word(t_sb *sb, t_tokenizer *tokenizer)
{
	while (peek(tokenizer) && peek(tokenizer) != ' ' && peek(tokenizer) != '\''
		&& peek(tokenizer) != '"' && peek(tokenizer) != '|'
		&& peek(tokenizer) != '>' && peek(tokenizer) != '<'
		&& peek(tokenizer) != '&' && peek(tokenizer) != ')'
		&& peek(tokenizer) != '(' && peek(tokenizer) != '$')
		sb_append_char(sb, advance(tokenizer));
}

t_token	*tokenize_string(t_tokenizer *tk)
{
	char	c;
	t_sb	*sb;
	int		flag_expand;
	int		flag_qoute;

	tk->index--;
	sb = sb_create();
	flag_expand = 0;
	flag_qoute = 0;
	while (peek(tk) 
	&& peek(tk) != ' ' && peek(tk) != '|'
	&& peek(tk) != '>' && peek(tk) != '<'
	&& peek(tk) != '&' && peek(tk) != ')'
	&& peek(tk) != '(')
	{
		c = peek(tk);
		if (c == '\'')
			handle_single_qoute(sb, tk, &flag_qoute);
		else if (c == '$')
			should_expand(sb, tk, &flag_expand);
		else if (c == '"')
			handle_double_qoute(sb, tk, &flag_expand, &flag_qoute);
		else
			handle_word(sb, tk);
	}
	return (new_token(STRING, sb_build(sb), flag_expand, flag_qoute));
}

static t_token	*handle_pipe_and_and(t_tokenizer *tokenizer, char c)
{
	if (c == '|')
	{
		if (match(tokenizer, '|'))
			return (new_token(OR, "||", 0, 0));
		return (new_token(PIPE, "|", 0, 0));
	}
	else if (c == '&')
	{
		if (match(tokenizer, '&'))
			return (new_token(AND, "&&", 0, 0));
		return (NULL);
	}
	return (NULL);
}

static t_token	*handle_redirect_and_paren(t_tokenizer *tokenizer, char c)
{
	if (c == '>')
	{
		if (match(tokenizer, '>'))
			return (new_token(APPEND, ">>", 0, 0));
		return (new_token(GREATER, ">", 0, 0));
	}
	else if (c == '<')
	{
		if (match(tokenizer, '<'))
			return (new_token(HERE_DOC, "<<", 0, 0));
		return (new_token(LESS, "<", 0, 0));
	}
	else if (c == '(')
		return (new_token(LPAREN, "(", 0, 0));
	else if (c == ')')
		return (new_token(RPAREN, ")", 0, 0));
	return (NULL);
}

t_token	*tokenizer_next(t_tokenizer *tokenizer)
{
	char	c;
	t_token	*token;

	c = advance(tokenizer);
	while (c == ' ' || c == '	')
		return (NULL);
	token = handle_pipe_and_and(tokenizer, c);
	if (token)
		return (token);
	token = handle_redirect_and_paren(tokenizer, c);
	if (token)
		return (token);
	return (tokenize_string(tokenizer));
}
