/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/18 10:39:02 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/06 10:06:06 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_H
# define ARRAY_H

# include "../libft/libft.h"
# include <stdio.h>
# include <stdlib.h>
# define ARRAY_RESIZE_FACTOR 2

typedef struct s_array
{
	void	**arr;
	size_t	len;
	size_t	cap;
}			t_array;

t_array		*array_create(void);
void		array_destroy(t_array *array, void (*fn)(void *));
void		free_element(void *element);
int			array_push(t_array *array, void *element);
#endif
