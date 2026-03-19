/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 09:24:10 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 10:25:36 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Add to libft ?
char	*ft_char_to_str(char c)
{
	char	*str;

	str = malloc(2);
	if (!str)
		return (NULL);
	str[0] = c;
	str[1] = '\0';
	return (str);
}

void	free_array(char **array)
{
	char	**tmp_array;

	if (!array)
		return ;
	tmp_array = array;
	while (*array)
	{
		free(*array);
		array++;
	}
	free(tmp_array);
}

int    ft_arrlen(char **arr)
{
    int i;

    i = 0;
    while (arr && arr[i])
        i++;
    return (i);
}

// ne faut-il pas proteger les strdup ?
// est-ce qu'on peut simplifer le dernier while ?
char	**join_arrays(char **arr1, char **arr2)
{
	int		len1;
	int		len2;
	int		i;
	char	**new_arr;

	len1 = ft_arrlen(arr1);
	len2 = ft_arrlen(arr2);
	new_arr = malloc(sizeof(char *) * (len1 + len2 + 1));
	if (!new_arr)
		return (NULL);
	i = -1;
	while (++i < len1)
		new_arr[i] = ft_strdup(arr1[i]);
	len2 = 0;
	while (arr2 && arr2[len2])
		new_arr[i++] = ft_strdup(arr2[len2++]);
	new_arr[i] = NULL;
	return (new_arr);
}

