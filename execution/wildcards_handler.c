/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_handler.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 10:05:23 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/06 12:24:54 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_array	*get_content_from_cwd(void)
{
	char			*cwd;
	DIR				*dir;
	t_array			*ret;
	struct dirent	*entry;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		return (NULL);
	dir = opendir(cwd);
	ret = array_create();
	if (dir == NULL)
	{
		perror("opendir");
		return (NULL);
	}
	while (1)
	{
		entry = readdir(dir);
		if (entry == NULL)
			break ;
		array_push(ret, ft_strdup(entry->d_name));
	}
	closedir(dir);
	free(cwd);
	return (ret);
}

void	get_all_without_matching(t_array *content_dir, t_array *array_ret)
{
	size_t	i;
	char	*name_dir_or_file;

	i = 0;
	while (i < content_dir->len)
	{
		name_dir_or_file = ((char *)content_dir->arr[i]);
		if (name_dir_or_file[0] == '.')
		{
			i++;
			continue ;
		}
		array_push(array_ret, ft_strdup(name_dir_or_file));
		i++;
	}
	array_destroy(content_dir, &free_element);
}

void	search_from_last(t_array *content_dir, t_array *array_ret,
		char *specified)
{
	size_t	i;
	char	*name_dir_or_file;

	i = 0;
	while (i < content_dir->len)
	{
		name_dir_or_file = ((char *)content_dir->arr[i]);
		if (name_dir_or_file[0] == '.')
		{
			i++;
			continue ;
		}
		if (ft_strlen(name_dir_or_file) >= ft_strlen(specified)
			&& !ft_strncmp(name_dir_or_file + (ft_strlen(name_dir_or_file)
					- ft_strlen(specified)), specified, ft_strlen(specified)))
			array_push(array_ret, ft_strdup(name_dir_or_file));
		i++;
	}
}

void	search_from_begin(t_array *content_dir, t_array *array_ret,
		char *specified)
{
	char	*new_specified;
	char	*name_dir_or_file;
	size_t	j;
	size_t	i;

	i = 0;
	while (specified[i] && specified[i] != '*')
		i++;
	j = i;
	while (specified[j] && specified[j] == '*')
		j++;
	if (specified[j])
		return ;
	new_specified = ft_substr(specified, 0, i);
	while (i < content_dir->len)
	{
		name_dir_or_file = ((char *)content_dir->arr[i]);
		if (ft_strlen(name_dir_or_file) >= ft_strlen(new_specified)
			&& !ft_strncmp(name_dir_or_file, new_specified,
				ft_strlen(new_specified)))
			array_push(array_ret, ft_strdup(name_dir_or_file));
		i++;
	}
	free(new_specified);
}

void	search_from_midle(t_array *content_dir, t_array *array_ret,
		char *specified)
{
	char	*new_specified;
	char	*name_dir_or_file;
	size_t	j;
	size_t	i;

	i = 0;
	while (specified[i] && specified[i] != '*')
		i++;
	j = i;
	while (specified[j] && specified[j] == '*')
		j++;
	if (specified[j])
		return ;
	new_specified = ft_substr(specified, 0, i);
	while (i < content_dir->len)
	{
		name_dir_or_file = ((char *)content_dir->arr[i]);
		if (ft_strnstr(name_dir_or_file, new_specified,
				ft_strlen(name_dir_or_file)))
			array_push(array_ret, ft_strdup(name_dir_or_file));
		i++;
	}
	free(new_specified);
}
