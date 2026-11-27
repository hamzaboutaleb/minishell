/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_parser.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 13:07:14 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 20:50:15 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./parser.h"
#include <signal.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>

void	f7(t_file_data *dtf, t_parser *p, t_token *tok)
{
	if (tok->type == GREATER)
	{
		p_advance(p);
		dtf->flag = O_CREAT | O_WRONLY | O_TRUNC;
		dtf->her_doc_fd = 0;
		dtf->in_or_out = 1;
		return ;
	}
	if (tok->type == APPEND)
	{
		p_advance(p);
		dtf->flag = O_CREAT | O_WRONLY | O_APPEND;
		dtf->her_doc_fd = 0;
		dtf->in_or_out = 1;
		return ;
	}
}

static void	check_redir_operator(t_parser *p, t_file_data *dtf)
{
	t_token	*tok;

	tok = p_peek(p);
	if (tok->type == HERE_DOC)
	{
		herdoc_case(p, dtf);
		return ;
	}
	if (tok->type == LESS)
	{
		p_advance(p);
		dtf->flag = O_RDONLY;
		dtf->in_or_out = 0;
		dtf->her_doc_fd = 0;
		return ;
	}
	f7(dtf, p, tok);
}

static t_file_data	*getdatafile(t_parser *p)
{
	t_token		*tok;
	t_file_data	*dtf;

	dtf = malloc(sizeof(t_file_data));
	if (!dtf)
		return (NULL);
	check_redir_operator(p, dtf);
	tok = p_peek(p);
	checkerrortype(p, STRING);
	if (p->error)
	{
		free(dtf);
		return (NULL);
	}
	dtf->file_name = tok->value;
	return (dtf);
}

static size_t	get_len(t_parser *p)
{
	size_t	len;

	len = 0;
	while (p_peek(p) && p_peek(p)->type != AND && p_peek(p)->type != OR
		&& p_peek(p)->type != LPAREN && p_peek(p)->type != RPAREN)
	{
		p_advance(p);
		len++;
	}
	p->pos -= len;
	return (len);
}

t_ast_node	*p_redirection(t_ast_node *node_cmd, t_parser *p)
{
	t_ast_node	*node;
	size_t		i;
	t_file_data	**file_data;

	i = 0;
	file_data = malloc(sizeof(t_file_data *) * (get_len(p) + 1));
	while (p_peek(p) && !p->error)
	{
		if (!p_peek(p) || (p_peek(p)->type != LESS && p_peek(p)->type != GREATER
				&& p_peek(p)->type != APPEND && p_peek(p)->type != HERE_DOC))
			break ;
		file_data[i++] = getdatafile(p);
		if (!file_data[i - 1])
			return (free_previous(file_data, node_cmd));
	}
	file_data[i] = NULL;
	while (p_peek(p) && p_peek(p)->type == STRING)
	{
		array_push(node_cmd->data.command->flag_exp_args,
			((void *)&p_peek(p)->flag_expand));
		array_push(node_cmd->data.command->args, p_advance(p)->value);
	}
	node = node_redirection(node_cmd, file_data);
	return (node);
}
