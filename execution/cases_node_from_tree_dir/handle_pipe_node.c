/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_pipe_node.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 17:41:44 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 22:56:51 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	left_child(t_ast_node *root, t_in_out fds, char ***my_env,
		char ***my_exp)
{
	int	exit_status;

	exit_status = 0;
	fds.flag_sig = 0;
	exit_status = executetreeofcmd(root->data.binary->left, fds, my_env,
			my_exp);
	ft_free((void **)(*my_env));
	free_tree(root);
	exit(exit_status);
}

void	right_child(t_ast_node *root, t_in_out fds, char ***my_env,
		char ***my_exp)
{
	int	exit_status;

	exit_status = 0;
	fds.flag_sig = 0;
	exit_status = executetreeofcmd(root->data.binary->right, fds, my_env,
			my_exp);
	ft_free((void **)(*my_env));
	free_tree(root);
	exit(exit_status);
}

int	parent_procces(int left_pid, int right_pid, int *p_fd, int flag_sig)
{
	int	status;

	status = 0;
	close(p_fd[0]);
	close(p_fd[1]);
	if (flag_sig)
		signal(SIGINT, child_sig);
	waitpid(left_pid, &status, 0);
	waitpid(right_pid, &status, 0);
	return (ft_getexitstatus(status));
}

int	handlepipe(t_ast_node *root, t_in_out fds, char ***my_env, char ***my_exp)
{
	pid_t	left_pid;
	pid_t	right_pid;
	int		p_fd[2];

	if (pipe(p_fd))
		return (casepipefaild());
	left_pid = fork();
	signal(SIGINT, SIG_IGN);
	if (left_pid == 0)
	{
		close(p_fd[0]);
		fds.out = p_fd[1];
		left_child(root, fds, my_env, my_exp);
	}
	right_pid = fork();
	signal(SIGINT, SIG_IGN);
	if (right_pid == 0)
	{
		close(p_fd[1]);
		fds.in = p_fd[0];
		right_child(root, fds, my_env, my_exp);
	}
	else if (right_pid < 0)
		return (caseforkfaild(p_fd));
	return (parent_procces(left_pid, right_pid, p_fd, fds.flag_sig));
}
