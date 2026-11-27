/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_implementation.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 16:25:52 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/16 15:12:55 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	print_export(char **exp)
{
	int	i;

	i = 0;
	while (exp[i])
	{
		ft_putendl_fd(exp[i], 1);
		i++;
	}
	return (EXIT_SUCCESS);
}

void	add_line(char *line, char ***update_var, int flag)
{
	char	**stored;
	size_t	len;

	stored = get_cp(*update_var);
	ft_free((void **)(*update_var));
	len = get_how_much_line(stored);
	*update_var = malloc(sizeof(char *) * (len + 2));
	len = 0;
	while (stored[len])
	{
		(*update_var)[len] = ft_strdup(stored[len]);
		len++;
	}
	if (!flag)
		(*update_var)[len] = ft_strdup(line);
	else
	{
		(*update_var)[len] = ft_strjoin("declare -x ", line);
		if (flag != 2)
			add_double_quotes(&((*update_var)[len]));
	}
	(*update_var)[len + 1] = NULL;
	ft_free((void **)stored);
}

int	check_if_first_digit(char c, int flag, size_t *index)
{
	if (ft_isdigit(c))
	{
		if (flag)
		{
			(*index)++;
			return (EXIT_SUCCESS);
		}
		else
			return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	is_valide_name(char *var_name)
{
	size_t	i;
	int		flag;

	i = 0;
	flag = 0;
	while (var_name[i] && var_name[i] != '=')
	{
		if (var_name[i] == '+' && (var_name[i + 1] == '=') && i > 0)
			return (-1);
		if (var_name[i] == '_')
			i++;
		else if (ft_isalpha(var_name[i]))
		{
			flag = 1;
			i++;
		}
		if (check_if_first_digit(var_name[i], flag, &i))
			return (EXIT_FAILURE);
	}
	if (i == 0)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

void	join_content_of_target_var(char *to_add, char ***env, char ***exp)
{
	char	*var_name;
	char	*existing_value;
	char	*append_value;
	char	*tmp;
	char	*joined;

	var_name = ft_substr(to_add, 0, get_len_until_char(to_add, '+'));
	existing_value = get_line(*env, var_name, 0);
	append_value = ft_strdup(to_add + get_len_until_char(to_add, '=') + 1);
	if (existing_value)
	{
		tmp = ft_strjoin(existing_value, append_value);
		joined = ft_strjoin(var_name, tmp);
		(change_line(joined, env, 1), change_line(joined, exp, 0));
		free(tmp);
		free(existing_value);
	}
	else
	{
		joined = ft_strjoin(var_name, to_add + get_len_until_char(to_add, '='));
		(add_line(joined, env, 1), add_line(ft_strdup(joined), exp, 0));
	}
	free(joined);
	free(var_name);
	free(append_value);
}
