/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_expand_inside_herdoc1.c                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 12:43:37 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 16:39:49 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*expand_target_from_line(char *line, char **env)
{
	t_sb	*sb;
	size_t	index;

	index = 0;
	sb = sb_create();
	while (line[index])
	{
		if (line[index] == '\'')
			ft_single_quotes(sb, line, &index);
		else if (line[index] == '\"')
			ft_double_qoutes(sb, line, &index, env);
		else if (line[index] == '$')
			ft_dollar_sign(sb, line, &index, env);
		else
			sb_append_char(sb, line[index++]);
	}
	return (sb_build(sb));
}

void	start_expand_line_by_line(int fd_read, int fd_write, char **env)
{
	char	*line;
	char	*expand_line;

	while (1)
	{
		line = get_next_line(fd_read);
		if (!line)
			return ;
		if (ft_strchr(line, '$'))
		{
			expand_line = expand_target_from_line(line, env);
			ft_putstr_fd(expand_line, fd_write);
			free(expand_line);
		}
		else
			ft_putstr_fd(line, fd_write);
		free(line);
	}
}

int	get_new_fdfile_with_expanded_data(int read_from, char **env)
{
	int		fd_ret;
	char	*name;

	name = get_name_in_tmp();
	if (!name)
	{
		perror("malloc");
		return (-1);
	}
	fd_ret = open(name, O_RDWR | O_TRUNC | O_CREAT, 0766);
	if (fd_ret == -1)
	{
		perror("open");
		free(name);
		return (-1);
	}
	start_expand_line_by_line(read_from, fd_ret, env);
	close(fd_ret);
	fd_ret = open(name, O_RDONLY, 0766);
	free(name);
	return (fd_ret);
}

int	expand_inside_herdoc_if(int old_fd, char **env, int flag_expand)
{
	int	new_fd;

	if (!flag_expand)
	{
		new_fd = get_new_fdfile_with_expanded_data(old_fd, env);
		close(old_fd);
		return (new_fd);
	}
	return (old_fd);
}
