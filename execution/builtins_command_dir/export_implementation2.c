/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_implementation2.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 16:25:52 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 22:19:32 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	f2(t_array *args, char ***env, char ***exp, int i)
{
	if (check_if_existing_line((char *)(args->arr[i]), *env))
	{
		change_line((char *)(args->arr[i]), env, 1);
		change_line((char *)(args->arr[i]), exp, 0);
	}
	else
	{
		add_line((char *)(args->arr[i]), exp, 1);
		add_line((char *)(args->arr[i]), env, 0);
	}
}

int	handleexport(t_array *args, char ***env, char ***exp)
{
	size_t	i;
	int		flag;
	int		ret;

	i = -1;
	ret = EXIT_SUCCESS;
	if (!args->len)
		return (print_export(*exp));
	while (++i < args->len)
	{
		flag = is_valide_name((char *)(args->arr[i]));
		if (flag == 1)
		{
			not_a_valide_name((char *)(args->arr[i]));
			ret = EXIT_FAILURE;
		}
		if (flag == -1)
			join_content_of_target_var((char *)(args->arr[i]), env, exp);
		else if (ft_strchr((char *)(args->arr[i]), '='))
			f2(args, env, exp, i);
		else if (!check_if_existing_line((char *)(args->arr[i]), *env))
			add_line((char *)(args->arr[i]), exp, 2);
	}
	return (ret);
}
