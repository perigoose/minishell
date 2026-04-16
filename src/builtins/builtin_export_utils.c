/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:46 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 14:50:46 by lrussier         ###   ########.fr       */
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
		// pourquoi ne pas utiliser une fonctionnplus haut niveau ici ?
		// histoire de l'ownership qui est pris par new_env (notamment de value attention!!)
		node = new_env_var(ft_strdup(env->key), value, env->is_exported);
		if (!node)
		{
			free_env(cpy);
			return (NULL);
		}
		add_env_var_back(&cpy, node);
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
	tmp_exported = a->is_exported;
	a->key = b->key;
	a->value = b->value;
	a->is_exported = b->is_exported;
	b->key = tmp_key;
	b->value = tmp_value;
	b->is_exported = tmp_exported;
}

// TODO: rename i_len?
static void	sort_env(t_env *env)
{
	t_env	*i;
	t_env	*j;
	int		i_len;

	i = env;
	while (i && i->next)
	{
		j = i->next;
		i_len = ft_strlen(i->key);
		while (j)
		{
			// i_len + 1 non ?
			if (ft_strncmp(i->key, j->key, i_len) > 0)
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
		if (cur->is_exported)
		{
			if (cur->value)
				ft_printf("declare -x %s=\"%s\"\n", cur->key, cur->value);
			else
				ft_printf("declare -x %s\n", cur->key);
		}
		cur = cur->next;
	}
	free_env(cpy);
	return (0);
}
