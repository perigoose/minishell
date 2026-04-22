/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_print.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:46 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/21 18:11:13 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Creates an array of t_env, in order to sort keys more easily
// Includes variables with NULL value
static t_env	**build_array(t_env *env, int count)
{
	t_env	**array;
	int		i;

	array = malloc(sizeof(t_env *) * count);
	if (!array)
		return (NULL);
	i = 0;
	while (env)
	{
		if (env->is_exported)
			array[i++] = env;
		env = env->next;
	}
	return (array);
}

static void	sort_array(t_env **arr, int count)
{
	int		i;
	int		j;
	t_env	*tmp;

	i = 0;
	while (i <= count - 2)
	{
		j = i + 1;
		while (j <= count - 1)
		{
			if (ft_strcmp(arr[i]->key, arr[j]->key) > 0)
			{
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	print_var(t_env *var)
{
	if (var->value)
		ft_printf("declare -x %s=\"%s\"\n", var->key, var->value);
	else
		ft_printf("declare -x %s\n", var->key);
}

int	print_export(t_shell *shell)
{
	t_env	**arr;
	int		count;
	int		i;

	count = count_exported_env_var(shell->env);
	arr = build_array(shell->env, count);
	if (!arr)
		return (err_perror("export", shell));
	sort_array(arr, count);
	i = -1;
	while (++i < count)
		print_var(arr[i]);
	free(arr);
	return (0);
}
