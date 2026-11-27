/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:51:50 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 16:06:49 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	child_sig(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	g_var.exit_status = 130;
}

void	child_sig2(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	exit(130);
}

void	init_shell(t_shell *sh)
{
	setup_signals();
	sh->fds.in = 0;
	sh->fds.out = 1;
	sh->fds.flag_sig = 1;
	sh->tokenizer = tokenizer_create();
	sh->tokens = tokenize(sh->tokenizer);
}
