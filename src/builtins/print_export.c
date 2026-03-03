/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_export.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 13:04:49 by sthirry           #+#    #+#             */
/*   Updated: 2026/02/24 17:16:21 by sthirry          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_env	*dup_env(t_env *env)
{
	t_env		*cpy;
	t_env		*node;
	char		*value;

	cpy = NULL;
	while (env)
	{
		if (env->value)
			value = ft_strdup(env->value);
		else
			value = NULL;
		node = env_new(ft_strdup(env->key), value, env->exported);
		if (!node)
		{
			env_clear(cpy);
			return (NULL);
		}
		env_add_back(&cpy, node);
		env = env->next;
	}
	return (cpy);
}

static void	swap_env_nodes(t_env *a, t_env *b)
{
	char	*tmp_key;
	char	*tmp_value;
	int		tmp_exported;

	tmp_key = a->key;
	tmp_value = a->value;
	tmp_exported = a->exported;
	a->key = b->key;
	a->value = b->value;
	a->exported = b->exported;
	b->key = tmp_key;
	b->value = tmp_value;
	b->exported = tmp_exported;
}

static void	sort_env(t_env *env)
{
	t_env	*i;
	t_env	*j;

	i = env;
	while (i && i->next)
	{
		j = i->next;
		while (j)
		{
			if (ft_strcmp(i->key, j->key) > 0)
				swap_env_nodes(i, j);
			j = j->next;
		}
		i = i->next;
	}
}

int	print_export(t_shell *shell)
{
	t_env	*cpy;
	t_env	*cur;

	cpy = dup_env(shell->env);
	if (!cpy)
		return (1);
	sort_env(cpy);
	cur = cpy;
	while (cur)
	{
		if (cur->exported)
		{
			if (cur->value)
				printf("declare -x %s=\"%s\"\n", \
						cur->key, cur->value);
			else
				printf("declare -x %s\n", cur->key);
		}
		cur = cur->next;
	}
	env_clear(cpy);
	shell->last_status = 0;
	return (0);
}
