/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_check_and_handling.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:38:57 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/05 23:16:07 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	handlebuiltincmd(t_ast_node *root, char ***my_env, char ***my_exp)
{
	char	*str;

	str = root->data.command->name;
	if (!ft_strncmp(str, "cd", 3))
		return (handlecd(root->data.command->args, my_env, my_exp));
	if (!ft_strncmp(str, "echo", 5))
		return (handleecho(root->data.command->args));
	else if (!ft_strncmp(str, "env", 4))
		return (handleenv(my_env));
	else if (!ft_strncmp(str, "unset", 6))
		return (handleunset(root->data.command->args, my_env, my_exp));
	else if (!ft_strncmp(str, "export", 7))
		return (handleexport(root->data.command->args, my_env, my_exp));
	else if (!ft_strncmp(str, "exit", 5))
		handleexit(root, my_env, my_exp);
	else if (!ft_strncmp(str, "pwd", 4))
		return (handlepwd(*my_env));
	return (EXIT_FAILURE);
}

static int	true_condition(t_ast_node *node, t_in_out fds, char ***env,
		char ***exp)
{
	int	pid;
	int	status;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		redirectin_out(fds);
		status = handlebuiltincmd(node, env, exp);
		ft_free((void **)(*env));
		ft_free((void **)(*exp));
		free_tree(node);
		exit(status);
	}
	waitpid(pid, &status, 0);
	return (ft_getexitstatus(status));
}

int	maybe_fork_for_redirect(t_ast_node *node, t_in_out fds, char ***env,
		char ***exp)
{
	char	*name;
	t_array	*args;

	name = node->data.command->name;
	args = node->data.command->args;
	if (!strncmp("echo", name, 5))
		return (true_condition(node, fds, env, exp));
	else if (!ft_strncmp(name, "pwd", 4))
		return (true_condition(node, fds, env, exp));
	else if (!ft_strncmp(name, "export", 7) && args->len == 0)
		return (true_condition(node, fds, env, exp));
	else if (!ft_strncmp(name, "env", 4))
		return (true_condition(node, fds, env, exp));
	else
		return (handlebuiltincmd(node, env, exp));
}

int	checkbuiltincmd(char *str)
{
	if (!ft_strncmp(str, "cd", 3))
		return (0);
	else if (!ft_strncmp(str, "echo", 5))
		return (0);
	else if (!ft_strncmp(str, "export", 7))
		return (0);
	else if (!ft_strncmp(str, "unset", 6))
		return (0);
	else if (!ft_strncmp(str, "exit", 5))
		return (0);
	else if (!ft_strncmp(str, "pwd", 4))
		return (0);
	else if (!ft_strncmp(str, "env", 4))
		return (0);
	return (1);
}
