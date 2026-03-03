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

	value = get_env_variable_value(key, shell->env);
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
		return (ft_itoa(shell->exit_status));
	}
	if (!is_var_char(str[*i]))
		return (ft_strdup("$"));
	key = get_var_name(str, i);
	value = get_var_value(key, shell);
	free(key);
	return (value);
}

// TODO: Handle all the many potential errors (strdup, strjoin, ft_char_to_str...)
char	*expand_string(char *str, t_shell *shell)
{
	int		i;
	int		in_s;
	int		in_d;
	char	*result;
	char	*tmp;
	char	*tmp_2;
	char	*tmp_3;
	char	*tmp_4;

	i = 0;
	in_s = 0;
	in_d = 0;
	result = ft_strdup("");
	if (!result)
		return (NULL);
	while (str[i])
	{
		process_char(str[i], &in_s, &in_d);
		if (str[i] == '$' && !in_s)
		{
			tmp = process_dollar(str, &i, shell);
			tmp_2 = ft_strjoin(result, tmp);
			free(tmp);
			if (!tmp_2)
			{
				free(result);
				return (NULL);
			}
			result = tmp_2;
			continue ;
		}
		tmp_3 = ft_char_to_str(str[i]);
		if (!tmp_3)
			return (NULL);
		tmp_4 = ft_strjoin(result, tmp_3);
		free(tmp_3);
		if (!tmp_4)
			return (NULL);
		result = tmp_4;
		i++;
	}
	return (result);
}

char	is_var_char(char c)
{
	if (ft_isalnum(c) || c == '_')
		return (1);
	return (0);
}

void	expand_argv(char **argv, t_shell *shell)
{
	int		i;
	char	*expanded;

	i = 0;
	while (argv && argv[i])
	{
		expanded = expand_string(argv[i], shell);
		free(argv[i]);
		argv[i] = expanded;
		i++;
	}
}

void	expander(t_node	*node)
{
	while(node)
	{
		expand
		node = node->
	}
}


