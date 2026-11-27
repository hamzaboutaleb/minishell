/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_handling_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 14:59:08 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/05 23:07:46 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	increment_shell_level(char ***env, const char *line_name)
{
	size_t	i;
	char	*tmp;
	char	*tmp2;
	char	*new_line;
	int		shell_level;

	i = 0;
	while ((*env)[i])
	{
		if (!ft_strncmp((*env)[i], line_name, ft_strlen(line_name))
			&& (*env)[i][ft_strlen(line_name)] == '=')
		{
			tmp = (*env)[i];
			shell_level = ft_atoi(tmp + ft_strlen(line_name) + 1);
			tmp2 = ft_itoa(shell_level + 1);
			new_line = ft_strjoin(line_name, "=");
			(*env)[i] = ft_strjoin(new_line, tmp2);
			free(tmp);
			free(tmp2);
			free(new_line);
			break ;
		}
		i++;
	}
}
