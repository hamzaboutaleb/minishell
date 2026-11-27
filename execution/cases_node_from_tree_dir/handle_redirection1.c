/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirection1.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:34:52 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 22:10:13 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	f3(t_ast_node *root, int *in, int *out, size_t i)
{
	if (root->data.redir->file_data[i]->in_or_out)
	{
		closeprevious_fd(*out, 1);
		*out = open_out_file(root, i);
	}
	else
	{
		closeprevious_fd(*in, 0);
		*in = open_in_file(root, i);
	}
	if (*out == -1 || *in == -1)
		return (-1);
	return (EXIT_SUCCESS);
}

int	handleredirection(t_ast_node *root, t_in_out fds, char ***my_env,
		char ***my_exp)
{
	int	exit_status;
	int	i;
	int	fd_herdoc;

	exit_status = 0;
	i = -1;
	while (root->data.redir->file_data[++i])
	{
		if (!root->data.redir->file_data[i]->her_doc_fd)
		{
			if (f3(root, &(fds.in), &(fds.out), i) == -1)
				return (EXIT_FAILURE);
		}
		else
		{
			fd_herdoc = root->data.redir->file_data[i]->her_doc_fd;
			fds.in = expand_inside_herdoc_if(fd_herdoc, *my_env, \
			(root->data.redir->file_data[i]->her_doc_flag_expand));
		}
	}
	exit_status = executetreeofcmd(root->data.redir->child, fds, my_env,
			my_exp);
	return (exit_status);
}
