/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_implementation.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 16:30:50 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 00:08:44 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handlepwd(char **env)
{
	char	*current_working_dir;
	char	*old_pwd;

	current_working_dir = getcwd(NULL, 0);
	if (!current_working_dir)
	{
		old_pwd = handle_variable(ft_strdup("PWD"), env);
		ft_putendl_fd(old_pwd, 1);
		free(old_pwd);
		return (EXIT_SUCCESS);
	}
	ft_putendl_fd(current_working_dir, 1);
	free(current_working_dir);
	return (EXIT_SUCCESS);
}
