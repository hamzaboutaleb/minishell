/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   functions_for_error_case.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:52:26 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 20:44:11 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	commandnotfound(t_ast_node *root, char **my_env, char *message_error)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(root->data.command->name, 2);
	ft_putstr_fd(": ", 2);
	if (!ft_strncmp(message_error, "Success", ft_strlen(message_error)))
		ft_putstr_fd("No such file or directory", 2);
	else
		ft_putstr_fd(message_error, 2);
	ft_putstr_fd("\n", 2);
	free_tree(root);
	ft_free((void **)my_env);
	if (!ft_strncmp(message_error, "Permission denied",
			ft_strlen(message_error)))
		exit(126);
	exit(127);
}

int	ft_getexitstatus(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (EXIT_FAILURE);
}

int	casepipefaild(void)
{
	perror("pipe");
	return (EXIT_FAILURE);
}

void	*casemallocfaild(void **ptr)
{
	if (ptr)
		ft_free(ptr);
	perror("malloc");
	return (NULL);
}

int	caseforkfaild(int p_fd[2])
{
	perror("fork");
	close(p_fd[0]);
	close(p_fd[1]);
	return (EXIT_FAILURE);
}
