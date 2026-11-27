/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_expand_inside_herdoc.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 12:43:37 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 22:10:20 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_single_quotes(t_sb *sb, char *str, size_t *index)
{
	sb_append_char(sb, str[(*index)++]);
	while (str[*index] && str[*index] != '\'')
		sb_append_char(sb, str[(*index)++]);
	if (str[*index])
		sb_append_char(sb, str[(*index)++]);
}

void	ft_dollar_sign(t_sb *sb, char *str, size_t *index, char **env)
{
	char	*var_value;

	(*index)++;
	var_value = handle_variable(extract_var_name_from(str, index), env);
	if (!var_value)
		return ;
	sb_append(sb, var_value);
	free(var_value);
}

void	ft_double_qoutes(t_sb *sb, char *str, size_t *index, char **env)
{
	sb_append_char(sb, str[(*index)++]);
	while (str[*index] && str[*index] != '\"')
	{
		if (str[*index] == '$')
			ft_dollar_sign(sb, str, index, env);
		else
			sb_append_char(sb, str[(*index)++]);
	}
	if (str[*index])
		sb_append_char(sb, str[(*index)++]);
}
