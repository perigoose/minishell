/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_parsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 17:46:57 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/13 09:59:05 by lrussier         ###   ########.fr       */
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
		printf("%s %s", get_token_name(cmd->redirs->type), tmp->file);
		if (tmp->next)
			printf(" | ");
		tmp = tmp->next;
	}
	if (cmd->redirs)
		printf("\033[0m");
}

static void	print_node_recurs(t_node *node, int depth, int *is_last, int side)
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
	if (side == 1)
		printf("\033[2;3;35m  L\033[0m");
	else if (side == 2)
		printf("\033[2;3;35m  R\033[0m");
	printf("\n");
	// Gestion des enfants (Gauche = pas le dernier, Droite = le dernier)
	if (node->left)
	{
		is_last[depth] = 0;
		print_node_recurs(node->left, depth + 1, is_last, 1);
	}
	if (node->right)
	{
		is_last[depth] = 1;
		print_node_recurs(node->right, depth + 1, is_last, 2);
	}
}

void	print_ast(t_node *root)
{
	int	is_last[128];
	int	i;

	if (!root)
	{
		printf("(empty tree)\n");
		return ;
	}
	i = 0;
	while (i < 128)
		is_last[i++] = 0;
	// La racine est toujours considérée comme 'dernière' (pas de frère)
	is_last[0] = 1;
	print_node_recurs(root, 1, is_last, 0);
}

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
		printf("\n--- TOKENS ---\n\n");
		print_tokens(tokens);
		printf("\n\n");
	}
	ast = parse_and_or(&tokens);
	if (ast)
	{
		printf("--- AST ---\n");
		print_ast(ast);
		printf("\n");
	}
	else
		printf("Error: Parsing failed\n");
	// TODO: Free tokens & AST
	return (0);
}
