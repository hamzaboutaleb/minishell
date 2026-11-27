/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_handling.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:29:10 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 15:27:31 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_path(char ***my_env)
{
	int		i;
	int		j;
	char	*name;

	j = 0;
	i = 0;
	while ((*my_env)[i])
	{
		j = 0;
		while ((*my_env)[i][j] && (*my_env)[i][j] != '=')
			j++;
		name = ft_substr((*my_env)[i], 0, j);
		if (!ft_strncmp(name, "PATH", 4))
		{
			free(name);
			return (&(*my_env)[i][j + 1]);
		}
		free(name);
		i++;
	}
	return (NULL);
}

char	*ft_check_command(char *cmd, char *path)
{
	char	**splited_path;
	int		i;
	char	*join_path;
	char	*join_cmd;

	i = 0;
	if (path == NULL)
		return (NULL);
	splited_path = ft_split(path, ':');
	while (splited_path[i])
	{
		join_path = ft_strjoin(splited_path[i], "/");
		join_cmd = ft_strjoin(join_path, cmd);
		if (!access(join_cmd, F_OK | X_OK))
		{
			free(join_path);
			ft_free((void **)splited_path);
			return (join_cmd);
		}
		free(join_cmd);
		free(join_path);
		i++;
	}
	ft_free((void **)splited_path);
	return (NULL);
}

char	**join_cmd_with_path(char **cmd, char ***my_env)
{
	char	*path;
	char	**res;
	char	*new_cmd;

	res = cmd;
	path = get_path(my_env);
	new_cmd = ft_check_command(cmd[0], path);
	if (new_cmd != NULL)
	{
		if (access(new_cmd, F_OK | X_OK) != 0)
		{
			free(new_cmd);
			res = NULL;
		}
		else
		{
			free(cmd[0]);
			cmd[0] = new_cmd;
		}
	}
	else
		res = NULL;
	return (res);
}

char	**get_command(char *str, char ***my_env)
{
	char	**cmd;
	char	**res;
	char	*tmp;

	tmp = ft_strtrim(str, " 	");
	cmd = ft_split(tmp, ' ');
	res = cmd;
	if (cmd == NULL)
		exit(EXIT_FAILURE);
	if (cmd[0] == NULL)
		res = NULL;
	else if (cmd[0][0] == '.' || cmd[0][0] == '/')
	{
		if (access(cmd[0], F_OK | X_OK) != 0)
			res = NULL;
	}
	else
		res = join_cmd_with_path(cmd, my_env);
	free(tmp);
	if (!res)
		ft_free((void **)cmd);
	return (res);
}

void	exec_cmd(t_ast_node *root, char ***my_env)
{
	char	**s_cmd;
	char	**s_arg;
	size_t	i;

	i = 0;
	s_cmd = get_command(root->data.command->name, my_env);
	increment_shell_level(my_env, "SHLVL");
	if (s_cmd)
	{
		if (root->data.command->args->len)
		{
			s_arg = malloc(8 * (root->data.command->args->len + 2));
			s_arg[0] = s_cmd[0];
			while (++i < root->data.command->args->len + 1)
				s_arg[i] = (char *)root->data.command->args->arr[i - 1];
			s_arg[i] = NULL;
			execve(s_arg[0], s_arg, (*my_env));
			commandnotfound(root, *my_env, strerror(errno));
		}
		else
			execve(s_cmd[0], s_cmd, (*my_env));
		commandnotfound(root, *my_env, strerror(errno));
	}
	else
		commandnotfound(root, *my_env, strerror(errno));
}
