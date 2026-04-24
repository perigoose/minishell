/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variables_expansion.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 16:09:45 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 17:06:55 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_variable_name(char *str, int *i)
{
	int	start;

	start = *i;
	while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_'))
		(*i)++;
	return (ft_substr(str, start, *i - start));
}

static char	*get_variable_value(char *key, t_sh *sh)
{
	char	*value;

	value = get_env_var_value(sh->env, key);
	if (!value)
		return (ft_strdup(""));
	return (ft_strdup(value));
}

static char	*process_dollar(char *str, int *i, t_sh *sh)
{
	char	*key;
	char	*value;

	(*i)++;
	if (str[*i] == '?')
	{
		(*i)++;
		return (ft_itoa(sh->exit_status));
	}
	if (!ft_isalnum(str[*i]) && str[*i] != '_')
		return (ft_strdup("$"));
	key = get_variable_name(str, i);
	if (!key)
		return (NULL);
	value = get_variable_value(key, sh);
	free(key);
	return (value);
}

static char *append_char(char *result, char c)
{
	char	*chunk;

	chunk = ft_char_to_str(c);
	return (ft_strjoinfree(result, chunk, BOTH));
}

static char	*append_dollar(char *result, char *str, int *i, t_sh *sh)
{
	char	*tmp;

	tmp = process_dollar(str, i, sh);
	return (ft_strjoinfree(result, tmp, BOTH));
}

// Expand $VAR and $? into a string
char	*expand_raw(char *str, t_sh *sh)
{
	int		i;
	char	*result;

	i = 0;
	result = ft_strdup("");
	if (!result)
		return (NULL);
	while (result && str[i])
	{
		if (str[i] == '$')
			result = append_dollar(result, str, &i, sh);
		else
			result = append_char(result, str[i++]);
	}
	return (result);
}

// Expand a single segment based on its quote_type
static char	*expand_segments(t_segment *segments, t_sh *sh)
{
	char	*result;
	char	*expanded;
	char	*tmp;

	result = ft_strdup("");
	while (segments)
	{
		if (segments->quote_type == SINGLE_QUOTED)
			expanded = ft_strdup(segments->str);
		else
			expanded = expand_raw(segments->str, sh);
		tmp = ft_strjoin(result, expanded);
		free(result);
		free(expanded);
		result = tmp;
		segments = segments->next;
	}
	return (result);
}

static void	remove_argv_at(t_cmd *cmd, int i)
{
	while (cmd->argv[i + 1])
	{
		cmd->argv[i] = cmd->argv[i + 1];
		cmd->seg_array[i] = cmd->seg_array[i + 1];
		i++;
	}
	cmd->argv[i] = NULL;
	cmd->seg_array[i] = NULL;
}

void	variable_expansion(t_cmd *cmd, t_sh *sh)
{
	int		i;
	char	*expanded;

	i = 0;
	while (cmd->argv && cmd->argv[i])
	{
		if (cmd->seg_array && cmd->seg_array[i])
			expanded = expand_segments(cmd->seg_array[i], sh);
		else
			expanded = expand_raw(cmd->argv[i], sh);
		free(cmd->argv[i]);
		// TOCHECK: was_quoted(cmd, i)
		// 			car "$lol" doit rester "" dans argv
		// 			(bash conserve les mots quotés vides)
		// 			alors que $lol sans quotes doit disparaître
		if (!*expanded && !was_quoted(cmd, i))
		{
			free(expanded);
			remove_argv_at(cmd, i);
		}
		else
			cmd->argv[i++] = expanded;
	}
}

void	expand_argv(t_cmd *cmd, t_sh *sh)
{
	int	i;

	// a-t-on vraiment besoin de cette protection?
	// apparamment oui pour les redirections sans commandes
	if (!cmd || !cmd->argv)
		return ;
	i = 0;
	while (cmd->seg_array && cmd->seg_array[i])
	{
		encode_quoted_stars(cmd->seg_array[i]);
		i++;
	}
	variable_expansion(cmd, sh);
	expand_wildcards_in_cmd(cmd);
}
