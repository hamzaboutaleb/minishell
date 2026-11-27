/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   other_free.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 18:50:12 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/08 11:36:19 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void	free_all_command(t_ast_node *node)
{
	free(node->data.command->name);
	array_destroy(node->data.command->args, &free_element);
	if (node->data.command->flag_exp_args)
		array_destroy(node->data.command->flag_exp_args, NULL);
	free(node->data.command);
}

void	free_node(t_ast_node *node)
{
	if (!node)
		return ;
	if (node->type == NODE_COMMAND)
		free_all_command(node);
	if (node->type == NODE_REDIR)
	{
		free_node(node->data.redir->child);
		ft_free((void **)node->data.redir->file_data);
		free(node->data.redir);
	}
	if (node->type == NODE_SUBSHELL)
	{
		free_node(node->data.subshell->child);
		free(node->data.subshell);
	}
	if (node->type == NODE_AND || node->type == NODE_OR
		|| node->type == NODE_PIPELINE)
	{
		free_node(node->data.binary->left);
		free_node(node->data.binary->right);
		free(node->data.binary);
	}
	free(node);
}

void	ft_free(void **adress)
{
	int	i;

	i = 0;
	while (adress[i])
	{
		free(adress[i]);
		i++;
	}
	free(adress);
}
