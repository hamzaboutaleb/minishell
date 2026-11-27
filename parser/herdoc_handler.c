/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   herdoc_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 22:55:11 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 19:31:05 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./parser.h"

static char	*generate_random_name_for_the_file(int j)
{
	char	buffer[16];
	char	*ret;
	ssize_t	bytesread;
	int		fd;

	ret = malloc(5);
	fd = open("/dev/random", O_RDONLY);
	while (fd != -1)
	{
		bytesread = read(fd, buffer, 15);
		buffer[bytesread] = '\0';
		while (--bytesread >= 0)
		{
			if (j == 4)
			{
				close(fd);
				ret[j] = '\0';
				return (ret);
			}
			if (ft_isprint(buffer[bytesread]))
				ret[j++] = buffer[bytesread];
		}
	}
	free(ret);
	return (NULL);
}

char	*get_name_in_tmp(void)
{
	char	*name;
	char	*path_name;

	name = generate_random_name_for_the_file(0);
	if (name == NULL)
		return (NULL);
	path_name = ft_strjoin("/tmp/", name);
	free(name);
	return (path_name);
}

void	read_from_here_doc(char *dile, char *path_name)
{
	char	*buffer;
	int		fd;

	fd = open(path_name, O_RDWR | O_TRUNC | O_CREAT, 0766);
	while (fd != -1)
	{
		buffer = readline("> ");
		if (!buffer)
		{
			ft_putstr_fd("minishell: warning: here-document at line 14 delimited by end-of-file wanted ", 2);
			ft_putendl_fd(dile, 2);
			return ;
		}
		if (!ft_strncmp(dile, buffer, ft_strlen(dile))
			&& ft_strlen(buffer) == ft_strlen(dile))
		{
			close(fd);
			free(path_name);
			free(buffer);
			return ;
		}
		ft_putendl_fd(buffer, fd);
		free(buffer);
	}
}
