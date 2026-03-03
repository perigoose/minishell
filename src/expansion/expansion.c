/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 15:39:09 by sthirry           #+#    #+#             */
/*   Updated: 2026/03/03 11:30:24 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_var_name(char *str, int *i)
{
	int	start;

	start = *i;
	while (str[*i] && is_var_char(str[*i]))
		(*i)++;
	return (ft_substr(str, start, *i - start));
}

static char	*get_var_value(char *key, t_shell *shell)
{
	char	*value;

	value = env_get(shell->env, key);
	if (!value)
		return (ft_strdup(""));
	return (ft_strdup(value));
}

static void	process_char(char c, int *in_s, int *in_d)
{
	if (c == '\'' && !(*in_d))
		*in_s = !(*in_s);
	else if (c == '"' && !(*in_s))
		*in_d = !(*in_d);
}

static char	*process_dollar(char *str, int *i, t_shell *shell)
{
	char	*key;
	char	*value;

	(*i)++;
	if (str[*i] == '?')
	{
		(*i)++;
		return (ft_itoa(shell->last_status));
	}
	if (!is_var_char(str[*i]))
		return (ft_strdup("$"));
	key = get_var_name(str, i);
	value = get_var_value(key, shell);
	free(key);
	return (value);
}

char	*exp_str(char *str, t_shell *shell)
{
	int		i;
	int		in_s;
	int		in_d;
	char	*result;
	char	*tmp;

	i = 0;
	in_s = 0;
	in_d = 0;
	result = ft_strdup("");
	while (str[i])
	{
		process_char(str[i], &in_s, &in_d);
		if (str[i] == '$' && !in_s)
		{
			tmp = process_dollar(str, &i, shell);
			result = append_str(result, tmp);
			free(tmp);
			continue ;
		}
		result = append_char(result, str[i]);
		i++;
	}
	return (result);
}
