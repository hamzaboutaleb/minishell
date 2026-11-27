/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   and_or_handling.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:42:40 by oukhiar           #+#    #+#             */
/*   Updated: 2025/05/19 19:18:31 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handleand(t_ast_node *root, t_in_out fds, char ***my_env, char ***my_exp)
{
	int	exit_status;

	exit_status = 0;
	exit_status = executetreeofcmd(root->data.binary->left, fds, my_env,
			my_exp);
	if (exit_status == EXIT_SUCCESS)
		exit_status = executetreeofcmd(root->data.binary->right, fds, my_env,
				my_exp);
	return (exit_status);
}

int	handleor(t_ast_node *root, t_in_out fds, char ***my_env, char ***my_exp)
{
	int	exit_status;

	exit_status = 0;
	exit_status = executetreeofcmd(root->data.binary->left, fds, my_env,
			my_exp);
	if (exit_status != EXIT_SUCCESS)
		exit_status = executetreeofcmd(root->data.binary->right, fds, my_env,
				my_exp);
	return (exit_status);
}
