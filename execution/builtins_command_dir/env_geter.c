/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_geter.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:49:12 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 15:53:10 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_how_much_line(char **buffer)
{
	int	ret;

	if (!buffer)
		return (0);
	ret = 0;
	while (buffer[ret])
		ret++;
	return (ret);
}

char	**get_cp(char **src)
{
	char	**ret;
	int		i;

	i = 0;
	ret = (char **)malloc(sizeof(char *) * (get_how_much_line(src) + 1));
	if (!ret)
		return (casemallocfaild(NULL));
	while (src[i])
	{
		ret[i] = ft_strdup(src[i]);
		if (!ret[i])
			return (casemallocfaild((void **)ret));
		i++;
	}
	ret[i] = NULL;
	return (ret);
}

int	handleenv(char ***my_env)
{
	int		i;
	char	**check_cmd;

	check_cmd = get_command("env", my_env);
	i = -1;
	if (!check_cmd)
	{
		ft_putstr_fd("minishell: env: ", 2);
		ft_putstr_fd("No such file or directory", 2);
		ft_putstr_fd("\n", 2);
		return (127);
	}
	while ((*my_env)[++i])
	{
		if (!ft_strncmp((*my_env)[i], "?=", 2))
		{
			i++;
			continue ;
		}
		ft_putendl_fd((*my_env)[i], 1);
	}
	ft_free((void **)check_cmd);
	return (EXIT_SUCCESS);
}
