/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nodes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 18:36:35 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/08 12:38:38 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./parser.h"

t_ast_node	*node_string(char *value)
{
	t_ast_node	*node;

	if (!value)
		return (NULL);
	node = malloc(sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = NODE_STRING;
	node->data.string = malloc(sizeof(t_string_node));
	if (!node->data.string)
	{
		free(node);
		return (NULL);
	}
	node->data.string->value = value;
	return (node);
}

t_ast_node	*node_command(char *value, int flag)
{
	t_ast_node	*node;

	if (!value)
		return (NULL);
	node = malloc(sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = NODE_COMMAND;
	node->data.command = malloc(sizeof(t_command_node));
	if (!node->data.command)
		return (free(node), NULL);
	node->data.command->args = array_create();
	node->data.command->flag_exp_args = array_create();
	if (!node->data.command->args)
	{
		free(node->data.command);
		free(node);
		return (NULL);
	}
	node->data.command->name = value;
	node->data.command->flag_exp = flag;
	return (node);
}

t_ast_node	*node_pipe(t_ast_node *left, t_ast_node *right)
{
	t_ast_node	*node;

	node = malloc(sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = NODE_PIPELINE;
	node->data.binary = malloc(sizeof(t_binary_node));
	node->data.binary->left = left;
	node->data.binary->right = right;
	return (node);
}

t_ast_node	*node_or(t_ast_node *left, t_ast_node *right)
{
	t_ast_node	*node;

	node = malloc(sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = NODE_OR;
	node->data.binary = malloc(sizeof(t_binary_node));
	if (!node->data.binary)
	{
		free(node);
		return (NULL);
	}
	node->data.binary->left = left;
	node->data.binary->right = right;
	return (node);
}

t_ast_node	*node_and(t_ast_node *left, t_ast_node *right)
{
	t_ast_node	*node;

	node = malloc(sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = NODE_AND;
	node->data.binary = malloc(sizeof(t_binary_node));
	if (!node->data.binary)
	{
		free(node);
		return (NULL);
	}
	node->data.binary->left = left;
	node->data.binary->right = right;
	return (node);
}
