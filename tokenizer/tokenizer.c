/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/18 10:36:42 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/16 15:41:32 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"

t_tokenizer	*tokenizer_create(void)
{
	t_tokenizer	*tokenizer;

	tokenizer = malloc(sizeof(t_tokenizer));
	tokenizer->error = 0;
	if (!tokenizer)
		return (NULL);
	tokenizer->tokens = array_create();
	return (tokenizer);
}

t_array	*tokenize(t_tokenizer *tokenizer)
{
	t_token	*token;
	size_t	len;

	tokenizer->index = 0;
	tokenizer->start = 0;
	tokenizer->input = readline("minishell> ");
	if (!tokenizer->input)
	{
		write(2, "exit\n", 5);
		array_destroy(tokenizer->tokens, NULL);
		free(tokenizer);
		exit(0);
	}
	add_history(tokenizer->input);
	len = ft_strlen(tokenizer->input);
	while (tokenizer->index < len)
	{
		tokenizer->start = tokenizer->index;
		token = tokenizer_next(tokenizer);
		if (token)
			array_push(tokenizer->tokens, token);
		if (tokenizer->error)
			return (free(tokenizer->input), tokenizer->tokens);
	}
	free(tokenizer->input);
	return (tokenizer->tokens);
}

void	should_expand(t_sb *sb, t_tokenizer *tokenizer, int *flag)
{
	int		start;
	char	*name;
	char	*tmp;

	start = tokenizer->index;
	while (peek(tokenizer) && peek(tokenizer) != ' ' && peek(tokenizer) != '\''
		&& peek(tokenizer) != '|' && peek(tokenizer) != '\"'
		&& peek(tokenizer) != '>' && peek(tokenizer) != '<'
		&& peek(tokenizer) != '&' && peek(tokenizer) != ')'
		&& peek(tokenizer) != '(')
		advance(tokenizer);
	name = ft_substr(tokenizer->input, start, tokenizer->index - start);
	tmp = name;
	name = ft_strjoin("", tmp);
	free(tmp);
	sb_append(sb, name);
	*flag = 1;
	free(name);
}

void	handle_double_qoute(t_sb *sb, t_tokenizer *tokenizer,
			int *flag, int *flag_qoute)
{
	char	c;

	c = advance(tokenizer);	
	while (peek(tokenizer) && peek(tokenizer) != '"')
	{
		c = advance(tokenizer);
		if (c == '$')
			should_expand(sb, tokenizer, flag);
		else
			sb_append_char(sb, c);
	}
	if (!peek(tokenizer))
	{
		ft_putstr_fd("unmatched qoute\n", 2);
		tokenizer->error = 1;
		return ;
	}
	advance(tokenizer);
	*flag_qoute = 1;
}

void	handle_single_qoute(t_sb *sb, t_tokenizer *tokenizer, int *flag_qoute)
{
	advance(tokenizer);
	while (peek(tokenizer) && peek(tokenizer) != '\'')
		sb_append_char(sb, advance(tokenizer));
	if (peek(tokenizer) != '\'')
	{
		ft_putstr_fd("unmatched qoute\n", 2);
		tokenizer->error = 1;
		return ;
	}
	else
		advance(tokenizer);
	*flag_qoute = 1;
}
