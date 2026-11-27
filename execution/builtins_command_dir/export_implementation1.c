/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_implementation1.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 16:25:52 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 22:20:10 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	f1(char ***update, char *line_add, size_t i, int flag)
{
	char	*tmp;

	tmp = (*update)[i];
	if (flag)
		(*update)[i] = ft_strdup(line_add);
	else
	{
		(*update)[i] = ft_strjoin("declare -x ", line_add);
		add_double_quotes(&((*update)[i]));
	}
	free(tmp);
}

void	change_line(char *line_add, char ***update, int flag)
{
	size_t	i;
	size_t	name_len;
	size_t	name_len_var;
	size_t	skiper;

	name_len = get_len_until_char(line_add, '=');
	i = 0;
	skiper = 0;
	if (!flag)
		skiper = 11;
	while ((*update)[i])
	{
		name_len_var = get_len_until_char(((*update)[i]) + skiper, '=');
		if (!ft_strncmp(((*update)[i]) + skiper, line_add, name_len)
			&& name_len_var == name_len)
		{
			f1(update, line_add, i, flag);
			break ;
		}
		i++;
	}
}

int	check_if_existing_line(char *name, char **env)
{
	size_t	i;
	size_t	name_len_env;
	size_t	name_len;

	i = 0;
	name_len = get_len_until_char(name, '=');
	while (env[i])
	{
		name_len_env = get_len_until_char(env[i], '=');
		if (!ft_strncmp(env[i], name, name_len) && name_len_env == name_len)
			return (1);
		i++;
	}
	return (0);
}

void	not_a_valide_name(char *name)
{
	ft_putstr_fd("minishell: export: ", 2);
	ft_putstr_fd(name, 2);
	ft_putendl_fd(": not a valid identifier", 2);
}

char	*get_line(char **buf, char *name, int flag)
{
	size_t	i;
	size_t	name_len;
	size_t	buf_len;
	size_t	skiper;

	i = 0;
	name_len = ft_strlen(name);
	skiper = 0;
	if (flag)
		skiper = 11;
	while (buf[i])
	{
		buf_len = get_len_until_char(buf[i] + skiper, '=');
		if (!ft_strncmp(name, buf[i] + skiper, name_len) && name_len == buf_len)
			return (ft_strdup(buf[i] + skiper + buf_len));
		i++;
	}
	return (NULL);
}
