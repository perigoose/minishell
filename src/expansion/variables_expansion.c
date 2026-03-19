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

// TODO: In entire file, handle all the many potential errors (strdup, strjoin, ft_char_to_str...)
// TODO: Review and understand this file

static char	*get_variable_name(char *str, int *i)
{
	int	start;

	start = *i;
	while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_'))
		(*i)++;
	return (ft_substr(str, start, *i - start));
}

static char	*get_variable_value(char *key, t_shell *shell)
{
	char	*value;

	value = get_env_variable_value(key, shell->env);
	if (!value)
		return (ft_strdup(""));
	return (ft_strdup(value));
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
	if (!ft_isalnum(str[*i]) && str[*i] != '_')
		return (ft_strdup("$"));
	key = get_variable_name(str, i);
	value = get_variable_value(key, shell);
	free(key);
	return (value);
}

// Expand $VAR and $? in a string
char	*expand_raw(char *str, t_shell *shell)
{
	int		i;
	char	*result;
	char	*tmp;
	char	*chunk;

	i = 0;
	result = ft_strdup("");
	while (str[i])
	{
		if (str[i] == '$')
		{
			tmp = process_dollar(str, &i, shell);
			chunk = ft_strjoin(result, tmp);
			free(result);
			free(tmp);
			result = chunk;
			continue ;
		}
		tmp = ft_char_to_str(str[i++]);
		chunk = ft_strjoin(result, tmp);
		free(result);
		free(tmp);
		result = chunk;
	}
	return (result);
}

// Expand a single segment based on its quote_type
static char	*expand_segments(t_word_segment *segments, t_shell *shell)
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
			expanded = expand_raw(segments->str, shell);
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
		cmd->arg_segments[i] = cmd->arg_segments[i + 1];
		i++;
	}
	cmd->argv[i] = NULL;
	cmd->arg_segments[i] = NULL;
}

static int	was_quoted(t_cmd *cmd, int i)
{
	t_word_segment	*seg;

	if (!cmd->arg_segments || !cmd->arg_segments[i])
		return (0);
	seg = cmd->arg_segments[i];
	while (seg)
	{
		if (seg->quote_type != UNQUOTED)
			return (1);
		seg = seg->next;
	}
	return (0);
}

void	variable_expansion(t_cmd *cmd, t_shell *shell)
{
	int		i;
	char	*expanded;

	i = 0;
	while (cmd->argv && cmd->argv[i])
	{
		if (cmd->arg_segments && cmd->arg_segments[i])
			expanded = expand_segments(cmd->arg_segments[i], shell);
		else
			expanded = expand_raw(cmd->argv[i], shell);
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

void	expand_argv(t_cmd *cmd, t_shell *shell)
{
	int	i;

	// a-t-on vraiment besoin de cette protection?
	// apparamment oui pour les redirections sans commandes
	if (!cmd || !cmd->argv)
		return ;
	i = 0;
	while (cmd->arg_segments && cmd->arg_segments[i])
	{
		encode_quoted_stars(cmd->arg_segments[i]);
		i++;
	}
	variable_expansion(cmd, shell);
	expand_wildcards_in_cmd(cmd);
}
