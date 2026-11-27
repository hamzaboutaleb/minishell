/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_parser1.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 13:07:14 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 19:02:28 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./parser.h"
#include <signal.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>

void	herdoc_sig(int sig)
{
	(void)sig;
	exit(130);
}

int	getexitstatus(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (EXIT_FAILURE);
}

static void	child_heredoc(t_parser *p, char *name_file)
{
	t_token	*tok;

	signal(SIGINT, herdoc_sig);
	tok = p_peek(p);
	if (!tok)
		exit(0);
	read_from_here_doc(tok->value, name_file);
	exit(0);
}

void	herdoc_case(t_parser *p, t_file_data *dtf)
{
	char	*name_file;
	int		pid;
	int		status;

	p_advance(p);
	name_file = get_name_in_tmp();
	pid = fork();
	if (pid == 0)
		child_heredoc(p, name_file);
	waitpid(pid, &status, 0);
	if (getexitstatus(status) == 130)
	{
		g_var.exit_status = 130;
		p->error = 1;
	}
	else
	{
		dtf->her_doc_fd = open(name_file, O_RDONLY, 0766);
		if (p_peek(p))
		{
			if (p_peek(p)->flag_qoute)
				dtf->her_doc_flag_expand = 1;
			else
				dtf->her_doc_flag_expand = 0;
		}
		free(name_file);
	}
}
