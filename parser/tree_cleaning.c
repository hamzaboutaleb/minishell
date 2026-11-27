/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_cleaning.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:55:24 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 22:34:16 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	free_command(t_command_node *cmd)
{
	if (cmd)
	{
		if (cmd->name)
			free(cmd->name);
		if (cmd->args)
			array_destroy(cmd->args, &free_element);
		if (cmd->flag_exp_args)
			array_destroy(cmd->flag_exp_args, NULL);
	}
	free(cmd);
}

void	free_tree(t_ast_node *ast)
{
	if (!ast)
		return ;
	if (ast->type == NODE_COMMAND)
		free_command(ast->data.command);
	if (ast->type == NODE_REDIR)
	{
		free_tree(ast->data.redir->child);
		ft_free((void **)ast->data.redir->file_data);
		free(ast->data.redir);
	}
	if (ast->type == NODE_SUBSHELL)
	{
		free_tree(ast->data.subshell->child);
		free(ast->data.subshell);
	}
	if (ast->type == NODE_AND || ast->type == NODE_OR
		|| ast->type == NODE_PIPELINE)
	{
		free_tree(ast->data.binary->left);
		free_tree(ast->data.binary->right);
		free(ast->data.binary);
	}
	free(ast);
}
