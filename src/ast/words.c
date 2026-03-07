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

static int	count_argv(char **argv)
{
	int	len;

	len = 0;
	while (argv && argv[len])
		len++;
	return (len);
}

static t_word_segment	*dup_segments(t_word_segment *segments)
{
	t_word_segment	*head;

	head = NULL;
	while (segments)
	{
		add_word_segment_back(&head, new_word_segment(ft_strdup(segments->str), segments->quote_type));
		segments = segments->next;
	}
	return (head);
}

static int	grow_arrays(t_cmd *cmd, int len, t_token *token)
{
	char			**nargv;
	t_word_segment	**nsegments;

	nargv = malloc((len + 2) * sizeof(char *));
	nsegments = malloc((len + 2) * sizeof(t_word_segment *));
	if (!nargv || !nsegments)
		return (0);
	if (len > 0)
	{
		ft_memcpy(nargv, cmd->argv, len * sizeof(char *));
		ft_memcpy(nsegments, cmd->arg_segments, len * sizeof(t_word_segment *));
	}
	nargv[len] = ft_strdup(token->content);
	nargv[len + 1] = NULL;
	nsegments[len] = dup_segments(token->segments);
	nsegments[len + 1] = NULL;
	free(cmd->argv);
	free(cmd->arg_segments);
	cmd->argv = nargv;
	cmd->arg_segments = nsegments;
	return (1);
}

int	handle_word_or_quoted_or_left_paren_token(t_cmd *cmd, t_token **token)
{
	int	len;

	len = count_argv(cmd->argv);
	if (!grow_arrays(cmd, len, *token))
		return (0);
	*token = (*token)->next;
	return (1);
}
