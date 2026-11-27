/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:34:52 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 22:06:10 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	redirectin_out(t_in_out fds)
{
	if (fds.in != STDIN_FILENO)
		dup2(fds.in, STDIN_FILENO);
	if (fds.out != STDOUT_FILENO)
		dup2(fds.out, STDOUT_FILENO);
	if (fds.in != STDIN_FILENO)
		close(fds.in);
	if (fds.out != STDOUT_FILENO)
		close(fds.out);
}

int	open_out_file(t_ast_node *root, size_t index)
{
	int		fd;
	char	*name;

	name = root->data.redir->file_data[index]->file_name;
	fd = open(name, root->data.redir->file_data[index]->flag, 0666);
	if (fd < 0)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(name, 2);
		ft_putstr_fd(": ", 2);
		ft_putendl_fd(strerror(errno), 2);
		return (-1);
	}
	return (fd);
}

int	open_in_file(t_ast_node *root, size_t index)
{
	int		fd;
	char	*name;

	name = root->data.redir->file_data[index]->file_name;
	fd = open(name, root->data.redir->file_data[index]->flag, 0666);
	if (fd < 0)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(name, 2);
		ft_putstr_fd(": ", 2);
		ft_putendl_fd(strerror(errno), 2);
		return (-1);
	}
	return (fd);
}

void	closeprevious_fd(int fd, int std_fd)
{
	if (fd != std_fd)
		close(fd);
}
