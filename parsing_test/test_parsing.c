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
			ft_putstr_fd("    ", 1);
		else
			ft_putstr_fd("│   ", 1);
		i++;
	}
	if (depth > 0)
	{
		if (is_last[depth - 1])
			ft_putstr_fd("└── ", 1);
		else
			ft_putstr_fd("├── ", 1);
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
		while (cmd->argv[i])
			ft_printf("\033[36m%s \033[m", cmd->argv[i++]);
	}
	tmp = cmd->redirs;
	if (tmp)
		ft_putstr_fd("\033[33m", 1);
	while (tmp)
	{
		ft_printf("[%d%s %s]", tmp->fd_org, get_token_name(tmp->type), tmp->file);
		tmp = tmp->next;
	}
	if (cmd->redirs)
		ft_putstr_fd("\033[m", 1);
}

static void	print_node_recurs(t_node *node, int depth, int *is_last)
{
	if (!node)
		return ;
	print_prefix(depth, is_last);
	if (node->type == NODE_PIPE)
		ft_putstr_fd("\033[1;31m|\033[m", 1);
	else if (node->type == NODE_AND)
		ft_putstr_fd("\033[1;32m&&\033[m", 1);
	else if (node->type == NODE_OR)
		ft_putstr_fd("\033[1;35m||\033[m", 1);
	else if (node->type == NODE_CMD)
		print_cmd_content(node->cmd);
	ft_putstr_fd("\n", 1);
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
	{
		ft_putendl_fd("Usage: ./ast_test (command is entered after launch)", 1);
		return (1);
	}
	(void)argv;
	input = readline("-> ");
	tokens = lexer(input);
	if (tokens)
	{
		ft_putendl_fd("\n\033[1;30;41m TOKENS \033[m\n", 1);
		print_tokens(tokens);
		ft_putstr_fd("\n", 1);
	}
	ast = parse_and_or(&tokens);
	if (ast)
	{
		ft_putendl_fd("\n\033[1;30;42m ABSTRACT SYNTAX TREE \033[m\n", 1);
		print_ast(ast);
		ft_putstr_fd("\n", 1);
	}
	else
		ft_putendl_fd("Error: Parsing failed", 1);
	return (0);
}
