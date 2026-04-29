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

static t_segment	*dup_segments(t_segment *src)
{
	t_segment	*head;
	t_segment	*new;

	head = NULL;
	while (src)
	{
		new = new_segment(src->str, src->quote_type);
		if (!new)
			return (free_segments(head), NULL);
		add_segment_back(&head, new);
		src = src->next;
	}
	return (head);
}

static int	alloc_new_arrays(int len, char ***new_argv, t_segment ***new_segs)
{
	*new_argv = malloc((len + 2) * sizeof(char *));
	if (!*new_argv)
		return (0);
	*new_segs = malloc((len + 2) * sizeof(t_segment *));
	if (!*new_segs)
		return (free(*new_argv), 0);
	return (1);
}

// new_argv et new_segs sont des copies superficielles de cmd->argv/seg_array.
// En cas d'echec, on free uniquement les containers, pas les elements:
// les pointeurs originaux restent owned par cmd->argv/seg_array.
static int	grow_cmd_argv(t_cmd *cmd, int len, t_token *token)
{
	char		**new_argv;
	t_segment	**new_segs;

	if (!alloc_new_arrays(len, &new_argv, &new_segs))
		return (0);
	ft_memcpy(new_argv, cmd->argv, len * sizeof(char *));
	ft_memcpy(new_segs, cmd->seg_array, len * sizeof(t_segment *));
	new_argv[len] = ft_strdup(token->content);
	if (!new_argv[len])
		return (free(new_argv), free(new_segs), 0);
	new_segs[len] = dup_segments(token->segments);
	if (!new_segs[len])
		return (free(new_argv[len]), free(new_argv), free(new_segs), 0);
	new_argv[len + 1] = NULL;
	new_segs[len + 1] = NULL;
	free(cmd->argv);
	free(cmd->seg_array);
	cmd->argv = new_argv;
	cmd->seg_array = new_segs;
	return (1);
}

int	add_word_to_cmd(t_cmd *cmd, t_token **token)
{
	int	len;

	len = count_argv(cmd->argv);
	if (!grow_cmd_argv(cmd, len, *token))
		return (0);
	*token = (*token)->next;
	return (1);
}
