/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 16:56:11 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/09 18:09:04 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// () > && || > | > redirections > mots

// ast *parse_and_or(void)
// {
//     AST *left;
//
//     left = parse_pipeline();
//     while (current_token_is(AND) || current_token_is(OR))
//     {
//         token = consume_token();
//         AST *right = parse_pipeline();
//         left = new_ast_node(token.type, left, right);
//     }
//     return left;
// }

// t_ast	*parse_and_or()
// {
// 	t_ast	left;
//
// 	left = parse_pipeline();
// }
//
// t_ast	*parse_expression(t_token tokens)
// {
// 	return parse_and_or();
// }


static int	is_control_operator(int type)
{
	return (type == PIPE
			|| type == AND
			|| type == OR
			|| type == RIGHT_PAREN);
}

static int	is_redirection(int type)
{
	return (type == REDIR_IN
			|| type == REDIR_OUT
			|| type == HEREDOC
			|| type == APPEND);
}

static int	is_word_or_quoted(int type)
{
	return (type == WORD
			|| type == SINGLE_QUOTED
			|| type == DOUBLE_QUOTED);
}

// Retun un entier est un peu degueu, changer ca ?
static int	append_redir(t_cmd *cmd, t_token *token)
{
	t_redir	*new;
	t_redir	*last;

	new = malloc(sizeof(t_redir));
	if (!new)
		return (0) ; // NULL ?
	new->type = token->type;
	new->file = ft_strdup(token->next->content);
	new->next = NULL;
	if (!new->file)
		return (0); // NULL ?
	if (!cmd->redirs)
		cmd->redirs = new;
	else {
		last = cmd->redirs;
		while (last->next)
			last = last->next;
		last->next = new;
	}
	return (1);
}

// char	**argv;	// ['echo', '-n', 'lucas', 'test', NULL] // comment gerer la taille de ce truc ?
// t_redir	*redirs; // this should be a pointer no ?
	

static char **append_arg(t_cmd *cmd, t_token *token)
{
	if (!cmd->argv)	
		cmd->argv
}

// correcte ?
t_node	*new_node(t_node_type type)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->cmd = malloc(sizeof(t_cmd));
	if (!node->cmd)
	{
		free(node);
		node = NULL;
		return (NULL);
	}
	node->type = type;
	node->left = NULL;
	node->right = NULL;
	node->cmd->argv = NULL;
	node->cmd->redirs = NULL;
	return (node);
}


// what about LEFT_PAREN ? Throw an error ?
t_node	*parse_simple_cmd(t_token **token)
{
	t_node	*node;

	node = new_node(NODE_CMD);
	if (!node)
		return (NULL);
	while (*token && !is_control_operator((*token)->type))		
	{
		if (is_redirection((*token)->type))
		{
			if ((*token)->next || !is_word_or_quoted((*token)->next->type))
				return (NULL);
			append_redir(node->cmd, *token);
			*token = (*token)->next->next;
		}
		// simple word
		else
		{
			append_arg(node->cmd, *token);
			*token = (*token)->next;
		}
	}
	return (node);
}
