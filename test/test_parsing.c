/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_parsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 17:46:57 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 12:00:44 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_prefix(int depth, int *is_last)
{
	int	i;

	i = 0;
	while (i < depth - 1)
	{
		if (is_last[i])
			printf("    ");
		else
			printf("│   ");
		i++;
	}
	if (depth > 0)
	{
		if (is_last[depth - 1])
			printf("└── ");
		else
			printf("├── ");
	}
}

static void	print_cmd_content(t_cmd *cmd)
{
	int		i;
	t_redir	*tmp;

	if (!cmd)
		return ;
	i = 0;
	if (cmd->argv)
	{
		printf(" \033[36m");
		while (cmd->argv[i])
			printf("%s ", cmd->argv[i++]);
		printf("\033[0m");
	}
	tmp = cmd->redirs;
	if (tmp)
		printf("\033[33m");
	while (tmp)
	{
		if (tmp->fd_org)
			printf("[%s%s %s]", tmp->fd_org, get_token_name(tmp->type), tmp->fd_dst);
		else
			printf("[%s %s]", get_token_name(tmp->type), tmp->fd_dst);
		tmp = tmp->next;
	}
	if (cmd->redirs)
		printf("\033[0m");
}

static void	print_node_recurs(t_node *node, int depth, int *is_last)
{
	if (!node)
		return ;
	print_prefix(depth, is_last);
	if (node->type == NODE_PIPE)
		printf("\033[1;31m|\033[0m");
	else if (node->type == NODE_AND)
		printf("\033[1;32m&&\033[0m");
	else if (node->type == NODE_OR)
		printf("\033[1;35m||\033[0m");
	else if (node->type == NODE_CMD)
		print_cmd_content(node->cmd);
	printf("\n");
	// Children hangling (Left = not the last one, Right = last one)
	if (node->left)
	{
		is_last[depth] = 0;
		print_node_recurs(node->left, depth + 1, is_last);
	}
	if (node->right)
	{
		is_last[depth] = 1;
		print_node_recurs(node->right, depth + 1, is_last);
	}
}

void	print_ast(t_node *root)
{
	int	is_last[128];
	int	i;

	i = 0;
	while (i < 128)
		is_last[i++] = 0;
	// The root is always considered as the last one, as it does not have brothers
	is_last[0] = 1;
	print_node_recurs(root, 1, is_last);
}

// TODO: Free tokens & AST at the end
int	main(int argc, char **argv)
{
	char	*input;
	t_token	*tokens;
	t_node	*ast;

	if (argc != 1)
		return (printf("Usage: ./ast_test (command is entered after launch)"), 1);
	(void)argv;
	input = readline("-> ");
	tokens = lexer(input);
	if (tokens)
	{
		printf("\n\033[1;30;41m TOKENS \033[m\n\n");
		print_tokens(tokens);
		printf("\n");
	}
	ast = parse_and_or(&tokens);
	if (ast)
	{
		printf("\n\033[1;30;42m ABSTRACT SYNTAX TREE \033[m\n\n");
		print_ast(ast);
		printf("\n");
	}
	else
		printf("Error: Parsing failed\n");
	return (0);
}
