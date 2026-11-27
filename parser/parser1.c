/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 11:08:21 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/07 20:42:21 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./parser.h"

t_ast_node	*node_subshell(t_ast_node *child)
{
	t_ast_node	*node;

	node = malloc(sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = NODE_SUBSHELL;
	node->data.subshell = malloc(sizeof(t_subshell));
	if (!node->data.subshell)
	{
		free(node);
		return (NULL);
	}
	node->data.subshell->child = child;
	return (node);
}

t_ast_node	*node_redirection(t_ast_node *child, t_file_data **file_data)
{
	t_ast_node	*node;

	node = malloc(sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = NODE_REDIR;
	node->data.redir = malloc(sizeof(t_redirection));
	if (!node->data.redir)
	{
		free(node);
		return (NULL);
	}
	node->data.redir->file_data = file_data;
	node->data.redir->child = child;
	return (node);
}

void	*free_previous(t_file_data **adress, t_ast_node *node)
{
	free_tree(node);
	ft_free((void **)adress);
	return (NULL);
}
