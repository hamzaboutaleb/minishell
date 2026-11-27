/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:51:50 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 16:32:28 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*f4(t_command_node *command, char *name, char ***my_env, size_t i)
{
	char	*tmp;

	tmp = NULL;
	if (!command->args->len)
		tmp = ft_strjoin("_=", name);
	else
	{
		(*my_env)[i] = ft_strjoin("_=", command->args->arr[command->args->len
				- 1]);
		tmp = (*my_env)[i];
	}
	add_line(tmp, my_env, 0);
	return (tmp);
}

void	set_last_execute_command(char ***my_env, t_command_node *command)
{
	size_t	i;
	char	*name;
	char	*tmp;

	i = 0;
	name = command->name;
	while ((*my_env)[i] && ft_strncmp((*my_env)[i], "_=", 2))
		i++;
	if (!((*my_env)[i]))
		tmp = f4(command, name, my_env, i);
	else
	{
		tmp = (*my_env)[i];
		if (!command->args->len)
			(*my_env)[i] = ft_strjoin("_=", name);
		else
			(*my_env)[i] = ft_strjoin("_=",
					command->args->arr[command->args->len - 1]);
	}
	free(tmp);
}

int	handlecmd(t_ast_node *root, t_in_out fds, char ***my_env, char ***my_exp)
{
	int	pid;
	int	status;

	check_wildcards(&(root->data.command->args));
	set_last_execute_command(my_env, root->data.command);
	if (!checkbuiltincmd(root->data.command->name))
		return (maybe_fork_for_redirect(root, fds, my_env, my_exp));
	pid = fork();
	signal(SIGINT, SIG_IGN);
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		redirectin_out(fds);
		exec_cmd(root, my_env);
	}
	if (fds.flag_sig == 1)
		signal(SIGINT, child_sig);
	else if (fds.flag_sig == -1)
		signal(SIGINT, child_sig2);
	waitpid(pid, &status, 0);
	if (g_var.exit_status == 130)
		return (g_var.exit_status);
	return (ft_getexitstatus(status));
}

int	handlesubshell(t_ast_node *root, t_in_out fds, char ***my_env,
		char ***my_exp)
{
	int	pid;
	int	status;

	pid = fork();
	signal(SIGINT, SIG_IGN);
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		fds.flag_sig = -1;
		status = executetreeofcmd(root->data.subshell->child, fds, my_env,
				my_exp);
		free_tree(root);
		ft_free((void **)(*my_env));
		exit(status);
	}
	else if (pid < 0)
	{
		perror("fork");
		return (EXIT_FAILURE);
	}
	waitpid(pid, &status, 0);
	return (ft_getexitstatus(status));
}

int	executetreeofcmd(t_ast_node *root, t_in_out fds, char ***my_env,
		char ***my_exp)
{
	if (root && root->type == NODE_COMMAND)
	{
		if (check_dollar_sign(root, *my_env))
			return (EXIT_SUCCESS);
		return (handlecmd(root, fds, my_env, my_exp));
	}
	else if (root && root->type == NODE_PIPELINE)
		return (handlepipe(root, fds, my_env, my_exp));
	else if (root && root->type == NODE_AND)
		return (handleand(root, fds, my_env, my_exp));
	else if (root && root->type == NODE_OR)
		return (handleor(root, fds, my_env, my_exp));
	else if (root && root->type == NODE_SUBSHELL)
		return (handlesubshell(root, fds, my_env, my_exp));
	else if (root && root->type == NODE_REDIR)
		return (handleredirection(root, fds, my_env, my_exp));
	return (EXIT_FAILURE);
}
