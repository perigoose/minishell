/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 11:17:32 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/25 11:19:04 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Extract var_name starting at *str, advance str; return name
static char	*parse_var_name(char **str)
{
	char	*start;

	start = *str;
	while (**str && (ft_isalnum(**str) || **str == '_'))
		(*str)++;
	return (ft_substr(start, 0, *str - start));
}

// Get var value as a fresh malloc'd string ("" if undefined)
static char	*get_expanded_value(char *key, t_sh *sh)
{
	char	*value;

	value = get_env_var_value(sh->env, key);
	if (!value)
		return (ft_strdup(""));
	return (ft_strdup(value));
}

// Process $VAR, $? or litteral $ when followed by a non-identifier
// Expand the $... starting at *str; advance str past the expansion
static char	*expand_dollar(char **str, t_sh *sh)
{
	char	*key;
	char	*value;

	(*str)++;
	if (**str == '?')
	{
		(*str)++;
		return (ft_itoa(sh->exit_status));
	}
	if (!ft_isalnum(**str) && **str != '_')
		return (ft_strdup("$"));
	key = parse_var_name(str);
	if (!key)
		return (NULL);
	value = get_expanded_value(key, sh);
	free(key);
	return (value);
}

// Append next character or expanded $ to result; advance str
static char	*expand_and_step(char *res, char **str, t_sh *sh)
{
	char	*chunk;

	if (**str == '$')
		chunk = expand_dollar(str, sh);
	else
		chunk = ft_char_to_str(*(*str)++);
	if (!chunk)
		return (free(res), NULL);
	return (ft_strjoinfree(res, chunk, BOTH));
}

// Expand $VAR and $? into a malloc'd string
char	*expander(char *str, t_sh *sh)
{
	char	*res;

	res = ft_strdup("");
	while (res && *str)
		res = expand_and_step(res, &str, sh);
	return (res);
}
