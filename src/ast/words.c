/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   words.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 18:02:14 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 18:03:35 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	**update_argv(char **argv, int len, char *word)
{
	char	**new_argv;
	int		i;

	new_argv = malloc((len + 2) * sizeof(char *));
	i = 0;
	while (i < len)
	{
		new_argv[i] = argv[i];
		i++;
	}
	new_argv[i] = ft_strdup(word);
	if (!new_argv[i++])
	{
		free(new_argv);
		return (NULL);
	}
	new_argv[i] = NULL;
	return (new_argv);
}

// NOTE: Maybe the "proper" way would be to use a linked list, and put into a char** at the very end
static char	**append_arg(char **argv, char *word)
{
	char	**new_argv;
	int		len;

	len = 0;
	while (argv && argv[len])
		len++;
	new_argv = update_argv(argv, len, word);
	if (!new_argv)
		return (NULL);
	free(argv);
	return (new_argv);
}

int	handle_word_or_quoted_or_left_paren_token(t_cmd *cmd, t_token **token)
{
	char	**tmp;

	tmp = append_arg(cmd->argv, (*token)->content);
	if (!tmp)
		return (0);
	cmd->argv = tmp;
	*token = (*token)->next;
	return (1);
}
