/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_implementation.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:05:32 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/04 15:27:12 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

size_t	get_len_until_char(char *str, char c)
{
	int	ret;

	ret = 0;
	if (!str)
		return (0);
	while (str[ret] != c && str[ret] != '\0')
		ret++;
	return (ret);
}

int	remove_line(int line_skip, char ***update_var)
{
	int		i;
	int		j;
	int		len;
	char	**stored;

	i = 0;
	j = 0;
	stored = get_cp(*update_var);
	len = get_how_much_line(*update_var);
	ft_free((void **)(*update_var));
	(*update_var) = (char **)malloc(sizeof(char *) * len);
	while (i < len)
	{
		if (i == line_skip)
		{
			i++;
			continue ;
		}
		(*update_var)[j] = ft_strdup(stored[i]);
		i++;
		j++;
	}
	(*update_var)[j] = NULL;
	ft_free((void **)stored);
	return (EXIT_SUCCESS);
}

int	check_env(t_array *args, char ***my_env)
{
	size_t	i;
	size_t	index;

	i = 0;
	while (i < args->len)
	{
		index = 0;
		while ((*my_env)[index])
		{
			if (!ft_strncmp((*my_env)[index], (char *)(args->arr[i]),
					ft_strlen((char *)(args->arr[i])))
				&& !(ft_strlen((char *)(args->arr[i]))
					- get_len_until_char((*my_env)[index], '=')))
			{
				remove_line(index, my_env);
				break ;
			}
			index++;
		}
		i++;
	}
	return (EXIT_SUCCESS);
}

int	check_export(t_array *args, char ***exp)
{
	size_t	i;
	size_t	index;

	i = 0;
	while (i < args->len)
	{
		index = 11;
		while ((*exp)[index])
		{
			if (!ft_strncmp((*exp)[index], (char *)(args->arr[i]),
					ft_strlen((char *)(args->arr[i])))
				&& !(ft_strlen((char *)(args->arr[i]))
					- get_len_until_char((*exp)[index], '=')))
			{
				remove_line(index, exp);
				break ;
			}
			index++;
		}
		i++;
	}
	return (EXIT_SUCCESS);
}

int	handleunset(t_array *args, char ***my_env, char ***my_exp)
{
	if (!args)
		return (EXIT_SUCCESS);
	check_env(args, my_env);
	check_export(args, my_exp);
	return (EXIT_SUCCESS);
}
