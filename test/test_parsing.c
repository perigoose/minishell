/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_parsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 17:46:57 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/12 16:10:58 by lrussier         ###   ########.fr       */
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
	// Arguments
	if (cmd->argv)
	{
		printf(" \033[36m"); // Cyan
		while (cmd->argv[i])
			printf("%s ", cmd->argv[i++]);
		printf("\033[0m");
	}
	// Redirections
	tmp = cmd->redirs;
	if (tmp)
		printf(" \033[33m<"); // Yellow
	while (tmp)
	{
		printf("(%d:%s)", tmp->type, tmp->file);
		tmp = tmp->next;
	}
	if (cmd->redirs)
		printf(">\033[0m");
}

static void	print_node_recursive(t_node *node, int depth, int *is_last, int is_left, int is_right)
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
	{
		// printf("\033[1;34m[CMD]\033[0m");
		print_cmd_content(node->cmd);
	}
	if (is_left)
		printf("\033[2;3;35m  L\033[0m");
	else if (is_right)
		printf("\033[2;3;35m  R\033[0m");
	printf("\n");
	// Gestion des enfants (Gauche = pas le dernier, Droite = le dernier)
	if (node->left)
	{
		is_last[depth] = 0;
		print_node_recursive(node->left, depth + 1, is_last, 1, 0);
	}
	if (node->right)
	{
		is_last[depth] = 1;
		print_node_recursive(node->right, depth + 1, is_last, 0, 1);
	}
}

void	print_ast(t_node *root)
{
	int	is_last[128]; // Max depth 128, suffisant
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
	print_node_recursive(root, 1, is_last, 0, 0);
}

int	main(int ac, char **av)
{
	t_token	*tokens;
	t_node	*ast;

	if (ac != 2)
		return (printf("Usage: ./ast_test \"command\"\n"), 1);
	tokens = lexer(av[1]);
	if (tokens)
	{
		printf("\n--- TOKENS ---\n\n");
		print_tokens(tokens);
		printf("\n\n");
	}
	ast = parse_and_or(&tokens);
	if (ast)
	{
		printf("=== AST ===\n");
		print_ast(ast);
		printf("\n");
	}
	else
		printf("Error: Parsing failed (syntax error?)\n");
	// TODO: Free tokens & AST
	return (0);
}
