/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 15:39:04 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 00:43:10 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_value_from_env(char *var_line)
{
	size_t	i;

	i = 0;
	while (var_line[i] && var_line[i] != '=')
		i++;
	i++;
	return (ft_strdup(var_line + i));
}

char	*handle_variable(char *var_name, char **env)
{
	size_t	i;
	size_t	name_len;

	i = 0;
	if (!var_name)
		return (NULL);
	while (env[i])
	{
		name_len = get_len_until_char(env[i], '=');
		if (!ft_strncmp(env[i], var_name, name_len)
			&& name_len == ft_strlen(var_name))
		{
			free(var_name);
			return (get_value_from_env(env[i]));
		}
		i++;
	}
	free(var_name);
	return (ft_strdup(""));
}

t_array	*copy_array_from(t_array *args, size_t from, int flag)
{
	t_array	*ret;
	int		*flag_ptr;

	ret = array_create();
	if (!flag)
	{
		while (from < args->len)
		{
			array_push(ret, ft_strdup(args->arr[from]));
			from++;
		}
	}
	else
	{
		while (args->len > from)
		{
			flag_ptr = ((int *)(args->arr[from]));
			array_push(ret, (void *)flag_ptr);
			from++;
		}
	}
	return (ret);
}

char	*extract_var_name_from(const char *str, size_t *index)
{
	size_t	start;

	start = *index;
	if (str[(*index)] == '?' && str[(*index) + 1] == '\0')
		return (ft_strdup("?"));
	while (str[*index] && (ft_isalnum(str[*index]) || str[*index] == '_'))
		(*index)++;
	return (ft_substr(str, start, *index - start));
}

char	*append_prev_with_current(char *previous, char *current)
{
	char	*combined;

	combined = ft_strjoin(previous, current);
	free(current);
	free(previous);
	return (combined);
}
