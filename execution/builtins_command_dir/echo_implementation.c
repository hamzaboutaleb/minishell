/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_implementation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:46:47 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/05 23:29:43 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_echo_print(char **str, size_t index, int flag)
{
	if (!flag)
		index = 0;
	while (str[index])
	{
		write(1, str[index], ft_strlen(str[index]));
		if (str[index + 1])
			write(1, " ", 1);
		index++;
	}
	if (!flag)
		write(1, "\n", 1);
	return (EXIT_SUCCESS);
}

void	skip_n(char *str, size_t *index, int *flag)
{
	while (str[*index] && str[*index] == 'n')
		(*index)++;
	if (!str[*index])
		*flag = 1;
	else
		*flag = 0;
}

int	handleecho(t_array *args)
{
	size_t	i;
	size_t	j;
	int		flag;
	char	*str;

	i = 0;
	flag = 0;
	while (i < args->len)
	{
		j = 0;
		if (!ft_strncmp((char *)args->arr[i], "-n", 2))
		{
			str = (char *)args->arr[i];
			j++;
			skip_n(str + j, &j, &flag);
			if (!flag)
				break ;
			i++;
		}
		else
			break ;
	}
	return (ft_echo_print((char **)args->arr, i, flag));
}
