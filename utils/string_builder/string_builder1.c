/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_builder1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 10:08:22 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/06 10:08:54 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./string_builder.h"

int	sb_append_char(t_sb *sb, char c)
{
	if (!sb)
		return (0);
	if (!sb_ensure_cap(sb, 1))
		return (0);
	sb->buffer[sb->len] = c;
	sb->len += 1;
	sb->buffer[sb->len] = '\0';
	return (1);
}

char	*sb_build(t_sb *sb)
{
	char	*s;

	if (!sb)
		return (NULL);
	s = sb->buffer;
	free(sb);
	return (s);
}
