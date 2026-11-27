/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_geter.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 20:43:56 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/05 23:44:01 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	add_double_quotes(char **adress)
{
	int		i;
	int		index;
	char	*buffer;

	i = 0;
	index = 0;
	buffer = malloc(sizeof(char) * (ft_strlen(*adress) + 3));
	if (!buffer)
		return ;
	while ((*adress)[index] != '=')
		index++;
	index++;
	while (i < index)
	{
		buffer[i] = (*adress)[i];
		i++;
	}
	buffer[index] = '\"';
	index++;
	while ((*adress)[i])
		buffer[index++] = (*adress)[i++];
	buffer[index] = '\"';
	buffer[index + 1] = '\0';
	free((*adress));
	(*adress) = buffer;
}

char	**get_cp_exp(char **env)
{
	int		i;
	char	**ret;

	i = 0;
	ret = malloc(sizeof(char *) * (get_how_much_line(env) + 1));
	while (env[i])
	{
		ret[i] = ft_strjoin("declare -x ", env[i]);
		add_double_quotes(&ret[i]);
		i++;
	}
	ret[i] = NULL;
	return (ret);
}
