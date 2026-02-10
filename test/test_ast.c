/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_ast.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 17:19:13 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/10 17:26:29 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void    print_indent(int level)
{
    while (level--)
        printf("    ");
}

void    print_ast(t_node *node, int level)
{
    int i;

    if (!node)
        return ;
    print_indent(level);

    if (node->type == NODE_PIPE)
        printf("\033[1;31m[PIPE]\033[0m\n");
    else if (node->type == NODE_AND)
        printf("\033[1;32m[AND]\033[0m\n");
    else if (node->type == NODE_OR)
        printf("\033[1;33m[OR]\033[0m\n");
    else if (node->type == NODE_CMD)
    {
        printf("\033[1;34m[CMD]\033[0m ");
        if (node->cmd && node->cmd->argv)
        {
            i = 0;
            while (node->cmd->argv[i])
                printf("%s ", node->cmd->argv[i++]);
        }
        // Tu peux ajouter une boucle ici pour print les redirs
        printf("\n");
    }

    // Récursion : d'abord gauche, puis droite
    print_ast(node->left, level + 1);
    print_ast(node->right, level + 1);
}

int main(int ac, char **av)
{
    t_token *tokens;
    t_node  *ast;

    if (ac < 2)
        return (printf("Usage: ./ast_test \"command\"\n"), 1);

    // 1. Lexer
    tokens = lexer(av[1]); 
    
    // 2. Parser
    // Note: parse_and_or prend un t_token**, on lui passe l'adresse du pointeur de tête
    ast = parse_and_or(&tokens);

    // 3. Visualisation
    if (ast)
    {
        printf("--- AST STRUCTURE ---\n");
        print_ast(ast, 0);
    }
    else
        printf("Error: Parsing failed (syntax error?)\n");

    // TODO: Free tokens & AST
    return (0);
}
