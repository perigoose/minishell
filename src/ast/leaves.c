/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   leaves.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 10:46:42 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 10:46:05 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Is returning an int fine? Or should it be pointer/NULLs ?
static int	append_redir(t_cmd *cmd, t_token *token)
{
	t_redir	*new;
	t_redir	*last;

	new = malloc(sizeof(t_redir));
	if (!new)
		return (0);
	new->type = token->type;
	new->next = NULL;
	if (token->content)
		new->fd_org = ft_strdup(token->content);
	else
		new->fd_org = NULL;
	new->fd_dst = ft_strdup(token->next->content);
	// TODO: same for fd_org
	if (!new->fd_dst)
	{
		free(new);
		return (0);
	}
	if (!cmd->redirs)
		cmd->redirs = new;
	else
	{
		last = cmd->redirs;
		while (last->next)
			last = last->next;
		last->next = new;
	}
	return (1);
}

// NOTE: Review how argvs' sizes are handled ?
static char	**append_arg(char **argv, char *word)
{
	char	**new_argv;
	int		len;
	int		i;

	len = 0;
	while (argv && argv[len])
		len++;
	new_argv = malloc((len + 2) * sizeof(char *));
	if (!new_argv)
		return (NULL);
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
	// We keep the eggs, but destroy the container
	free(argv);
	return (new_argv);
}

// TODO: Make this function more readable (add variables?...)
t_node	*parse_simple_cmd(t_token **token)
{
	t_node	*node;
	char	**tmp_argv;

	node = new_node(NODE_CMD);
	if (!node)
		return (NULL);
	while (*token && !is_control_operator((*token)->type))
	{
		if (is_redirection((*token)->type))
		{
			if (!(*token)->next || !is_word_or_quoted((*token)->next->type))
				return (NULL);
			if (!append_redir(node->cmd, *token))
				return (NULL);
			*token = (*token)->next->next;
		}
		else
		{
			tmp_argv = append_arg(node->cmd->argv, (*token)->content);
			if (!tmp_argv)
				return (NULL);
			node->cmd->argv = tmp_argv;
			*token = (*token)->next;
		}
	}
	return (node);
}
