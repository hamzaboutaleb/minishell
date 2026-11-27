/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_implementation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 12:12:36 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/05 12:13:27 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_param_is_digit(char *str)
{
	size_t	i;
	int		flag;

	i = 0;
	flag = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		flag = 1;
	while (str[i] && !flag)
	{
		if (!ft_isdigit(str[i]))
			flag = 1;
		i++;
	}
	if (flag)
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(str, 2);
		ft_putendl_fd(" numeric argument required", 2);
		return (0);
	}
	return (1);
}

int	get_code_of_exit(char *exit_code)
{
	int	ret;

	if (!check_param_is_digit(exit_code))
		ret = 2;
	else
		ret = (unsigned char)ft_atoi(exit_code);
	return (ret);
}

void	handleexit(t_ast_node *root, char ***env, char ***exp)
{
	int	status;

	status = 0;
	if (root->data.command->args && root->data.command->args->len == 1)
		status = get_code_of_exit((char *)(root->data.command->args->arr[0]));
	else if (root->data.command->args && root->data.command->args->len > 1)
	{
		if (!check_param_is_digit(root->data.command->args->arr[0]))
			status = 2;
		else
		{
			ft_putendl_fd("minishell: exit: too many arguments", 2);
			status = 1;
		}
	}
	ft_free((void **)(*env));
	ft_free((void **)(*exp));
	free_tree(root);
	exit(status);
}
