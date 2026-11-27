/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_implementation.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 15:23:07 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/05 22:39:25 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	case_error_checker(t_array *args)
{
	if (!args->len)
		return (EXIT_SUCCESS);
	if (args->len > 1)
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (EXIT_FAILURE);
	}
	if (access((char *)args->arr[0], F_OK) != 0)
	{
		ft_putstr_fd("minishell: cd: No such file or directory: ", 2);
		ft_putendl_fd(args->arr[0], 2);
		return (EXIT_FAILURE);
	}
	if (access((char *)args->arr[0], X_OK) != 0)
	{
		ft_putstr_fd("minishell: cd: permission denied: ", 2);
		ft_putendl_fd(args->arr[0], 2);
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

static int	change_directory(char *path, char **env)
{
	int		capture;
	char	*home;

	if (!path)
	{
		home = handle_variable(ft_strdup("HOME"), env);
		if (!ft_strlen(home))
		{
			ft_putendl_fd("minishell: cd: HOME not set", 2);
			free(home);
			return (EXIT_FAILURE);
		}
		capture = chdir(home);
		free(home);
	}
	else
		capture = chdir(path);
	if (capture)
	{
		ft_putendl_fd(strerror(errno), 2);
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	handlecd(t_array *args, char ***env, char ***exp)
{
	char	*old_wk;
	char	*curr_wk;
	char	*new_line_envirment;

	if (case_error_checker(args))
		return (EXIT_FAILURE);
	old_wk = getcwd(NULL, 0);
	if (change_directory((char *)args->arr[0], *env))
	{
		free(old_wk);
		return (EXIT_FAILURE);
	}
	new_line_envirment = ft_strjoin("OLDPWD=", old_wk);
	change_line(new_line_envirment, env, 1);
	change_line(new_line_envirment, exp, 0);
	curr_wk = getcwd(NULL, 0);
	free(new_line_envirment);
	new_line_envirment = ft_strjoin("PWD=", curr_wk);
	change_line(new_line_envirment, env, 1);
	change_line(new_line_envirment, exp, 0);
	free(new_line_envirment);
	free(curr_wk);
	free(old_wk);
	return (EXIT_SUCCESS);
}
