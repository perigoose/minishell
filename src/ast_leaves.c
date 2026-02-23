/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_leaves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 10:46:42 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 11:08:58 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Return un entier est un peu degueu, changer ca ?
static int	append_redir(t_cmd *cmd, t_token *token)
{
	t_redir	*new;
	t_redir	*last;

	new = malloc(sizeof(t_redir));
	if (!new)
		return (0);
		// or NULL ?
	new->type = token->type;
	new->next = NULL;
	if (token->content)
		new->fd_org = ft_strdup(token->content);
	else
		new->fd_org = NULL;
	new->fd_dst = ft_strdup(token->next->content);
	if (!new->fd_dst) // pareil a faire pour fd_org
	{
		free(new);
		return (0); // or NULL ?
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

// NOTE: reviser comment on gere la taille de argv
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
	// on garde les oeufs mais on detruit le conteneur
	free(argv);
	return (new_argv);
}

// What about LEFT_PAREN ? control_op ?
// LEFT_PAREN to be handled by parse_pipeline / parse_expression ?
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
			// handle failure (we should free everything and exit)
			if (!append_redir(node->cmd, *token))
				// TODO: free_ast(node);
				return (NULL);
			*token = (*token)->next->next;
		}
		// simple word
		else
		{
			tmp_argv = append_arg(node->cmd->argv, (*token)->content);
			if (!tmp_argv)
				// handle failure (we should free everything and exit)
				// TODO: free_ast(node);
				return (NULL);
			node->cmd->argv = tmp_argv;
			*token = (*token)->next;
		}
	}
	return (node);
}
