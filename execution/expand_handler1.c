/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_handler1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 15:39:04 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 12:09:48 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*expand_argument(const char *arg, char **env)
{
	char	*result;
	size_t	j;

	result = ft_strdup("");
	j = 0;
	while (arg[j])
	{
		if (arg[j] == '$')
		{
			if (j > 0)
				result = append_prev_with_current(result, ft_substr(arg, 0, j));
			j++;
			result = append_prev_with_current(result,
					handle_variable(extract_var_name_from(arg, &j), env));
		}
		else
			j++;
	}
	return (result);
}

t_array	*remove_emptyexpant(t_array *arr_of_arg, t_array *arr_of_flag)
{
	size_t	i;
	t_array	*ret;
	size_t	arg_len;
	int		somthing_removed;
	int		*flag_ptr;

	somthing_removed = 0;
	i = -1;
	ret = array_create();
	while (++i < arr_of_arg->len)
	{
		flag_ptr = arr_of_flag->arr[i];
		arg_len = ft_strlen((char *)(arr_of_arg->arr[i]));
		if (*flag_ptr && !arg_len)
		{
			somthing_removed = 1;
			continue ;
		}
		array_push(ret, ft_strdup((char *)(arr_of_arg->arr[i])));
	}
	if (!somthing_removed)
		return (array_destroy(ret, &free_element), NULL);
	return (ret);
}

void	check_dollar_sign_in_arg(t_ast_node *node, char **env)
{
	char	*arg;
	t_array	*tmp;
	size_t	i;
	char	*expanded;
	int		flag;

	i = -1;
	while (++i < node->data.command->args->len)
	{
		arg = (char *)node->data.command->args->arr[i];
		flag = *((int *)node->data.command->flag_exp_args->arr[i]);
		if (!flag)
			continue ;
		expanded = expand_argument(arg, env);
		free(node->data.command->args->arr[i]);
		node->data.command->args->arr[i] = expanded;
	}
	tmp = node->data.command->args;
	node->data.command->args = remove_emptyexpant(tmp,
			node->data.command->flag_exp_args);
	if (node->data.command->args)
		array_destroy(tmp, &free_element);
	else
		node->data.command->args = tmp;
}

void	remove_from_args(t_ast_node *node, size_t from)
{
	t_array	*tmp;

	if (from == 0 || from > node->data.command->args->len)
		return ;
	tmp = node->data.command->args;
	node->data.command->args = copy_array_from(tmp, from, 0);
	array_destroy(tmp, &free_element);
	tmp = node->data.command->flag_exp_args;
	node->data.command->flag_exp_args = copy_array_from(tmp, from, 1);
	array_destroy(tmp, NULL);
}
