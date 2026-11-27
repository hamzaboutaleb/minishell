/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 10:21:37 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/08 11:35:21 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./tokenizer.h"

t_token	*new_token(t_token_type type, char *value, int flag, int flag_qoute)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->type = type;
	token->value = value;
	token->flag_expand = flag;
	token->flag_qoute = flag_qoute;
	return (token);
}

void	free_token(void *v)
{
	t_token	*token;

	token = v;
	if (token->type == STRING)
	{
		free(token->value);
	}
	free(token);
}


char	advance(t_tokenizer *tokenizer)
{
	char	c;

	c = tokenizer->input[tokenizer->index++];
	return (c);
}

int	match(t_tokenizer *tokenizer, char c)
{
	char	curr;

	curr = tokenizer->input[tokenizer->index];
	if (curr == c)
	{
		tokenizer->index++;
		return (1);
	}
	return (0);
}

char	peek(t_tokenizer *tokenizer)
{
	return (tokenizer->input[tokenizer->index]);
}

char	prev(t_tokenizer *tokenizer)
{
	return (tokenizer->input[tokenizer->index - 1]);
}
