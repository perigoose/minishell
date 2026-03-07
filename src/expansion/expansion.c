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

// static void	process_char(char c, int *in_s, int *in_d)
// {
// 	if (c == '\'' && !(*in_d))
// 		*in_s = !(*in_s);
// 	else if (c == '"' && !(*in_s))
// 		*in_d = !(*in_d);
// }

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
static char	*expand_raw(char *str, t_shell *shell)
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
static char	*expand_segment(t_word_segment *segment, t_shell *shell)
{
	if (segment->quote_type == SINGLE_QUOTED)
		return (ft_strdup(segment->str));
	return(expand_raw(segment->str, shell));
}

// Expand all segments of a WORD token, concatenate
char	*expand_token(t_token *token, t_shell *shell)
{
	t_word_segment	*segment;
	char			*result;
	char			*expanded;
	char			*tmp;

	if (!token->segments)
		return (expand_raw(token->content, shell));
	result = ft_strdup("");
	segment = token->segments;
	while (segment)
	{
		expanded = expand_segment(segment, shell);
		tmp = ft_strjoin(result, expanded);
		free(result);
		free(expanded);
		result = tmp;
		segment = segment->next;
	}
	return (result);
}
