/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_print.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:46 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 14:02:37 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Creates array from t_env to sort keys more easily (including NULL values)
static t_env	**build_array(t_env *env, int cnt)
{
	t_env	**array;
	int		i;

	array = malloc(sizeof(t_env *) * cnt);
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

static void	sort_array(t_env **arr, int cnt)
{
	int		i;
	int		j;
	t_env	*tmp;

	i = 0;
	while (i <= cnt - 2)
	{
		j = i + 1;
		while (j <= cnt - 1)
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

int	print_export(t_sh *sh)
{
	t_env	**arr;
	int		cnt;
	int		i;

	cnt = cnt_exported_env_var(sh->env, 1);
	arr = build_array(sh->env, cnt);
	if (!arr)
		return (err_perror("export", sh));
	sort_array(arr, cnt);
	i = -1;
	while (++i < cnt)
		print_var(arr[i]);
	free(arr);
	return (0);
}
