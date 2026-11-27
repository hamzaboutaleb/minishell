/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_handler1.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 10:05:23 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 12:23:34 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_array	*get_target_content(char *specified, int flag)
{
	t_array	*content_dir;
	t_array	*ret;

	content_dir = get_content_from_cwd();
	if (!content_dir)
		return (NULL);
	if (!specified || !specified[0])
	{
		ret = array_create();
		get_all_without_matching(content_dir, ret);
		return (ret);
	}
	ret = array_create();
	if (flag && ft_strchr(specified, '*'))
		search_from_midle(content_dir, ret, specified);
	else if (ft_strchr(specified, '*'))
		search_from_begin(content_dir, ret, specified);
	else
		search_from_last(content_dir, ret, specified);
	array_destroy(content_dir, &free_element);
	return (ret);
}

t_array	*insert_new_values(t_array *array, t_array *new_values,
		size_t pos_to_add)
{
	t_array	*new;
	size_t	i;

	i = 0;
	new = array_create();
	while (i < pos_to_add)
		array_push(new, ft_strdup((char *)(array->arr[i++])));
	i = 0;
	while (new_values->len > i)
		array_push(new, ft_strdup((char *)(new_values->arr[i++])));
	while (++pos_to_add < array->len)
		array_push(new, ft_strdup((char *)(array->arr[pos_to_add])));
	array_destroy(new_values, &free_element);
	return (new);
}

void	handle_wildcards(t_array **args, size_t index)
{
	t_array	*new_values;
	t_array	*tmp;
	size_t	j;
	int		flag;
	char	*arg;

	j = 0;
	flag = 0;
	arg = (char *)((*args)->arr[index]);
	while (arg[j] && arg[j] == '*')
	{
		j++;
		if (!flag)
			flag = 1;
	}
	new_values = get_target_content(arg + j, flag);
	if (!new_values || !new_values->len)
	{
		if (new_values)
			array_destroy(new_values, NULL);
		return ;
	}
	tmp = *args;
	*args = insert_new_values(tmp, new_values, index);
	array_destroy(tmp, &free_element);
}

void	check_wildcards(t_array **args)
{
	size_t	i;

	i = 0;
	while (i < (*args)->len)
	{
		if (ft_strchr((char *)((*args)->arr[i]), '*'))
			handle_wildcards(args, i);
		i++;
	}
}
