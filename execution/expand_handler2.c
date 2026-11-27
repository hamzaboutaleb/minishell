/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_handler2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 15:39:04 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 12:18:44 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	f5(char **capture, t_ast_node *node, char **env)
{
	*capture = expand_argument(node->data.command->name, env);
	free(node->data.command->name);
	node->data.command->name = *capture;
}

void	get_main_cmd_from_args(t_ast_node *node, char **env, int *ret)
{
	size_t	i;
	char	*capture;
	int		flag_ptr;
	char	*cmd_tmp;

	i = 0;
	while (i < node->data.command->args->len)
	{
		cmd_tmp = node->data.command->name;
		node->data.command->name = ft_strdup(node->data.command->args->arr[i]);
		flag_ptr = *((int *)(node->data.command->flag_exp_args->arr[i]));
		if (flag_ptr)
			f5(&capture, node, env);
		else
		{
			i++;
			break ;
		}
		free(cmd_tmp);
		i++;
	}
	if (!ft_strlen(node->data.command->name))
		*ret = 1;
	remove_from_args(node, i);
}

void	check_dollar_sign_in_main_cmd(t_ast_node *node, char **env, int *ret)
{
	char	*cmd_tmp;
	char	*capture;

	if (!node->data.command->flag_exp)
		return ;
	capture = expand_argument(node->data.command->name, env);
	if (ft_strlen(capture) != 0)
	{
		cmd_tmp = node->data.command->name;
		node->data.command->name = capture;
		free(cmd_tmp);
		return ;
	}
	if (node->data.command->args->len == 0)
	{
		*ret = 1;
		free(capture);
		return ;
	}
	free(capture);
	get_main_cmd_from_args(node, env, ret);
}

int	check_dollar_sign(t_ast_node *node, char **env)
{
	int	ret;

	ret = 0;
	check_dollar_sign_in_main_cmd(node, env, &ret);
	if (node->data.command->args->len > 0)
		check_dollar_sign_in_arg(node, env);
	return (ret);
}
