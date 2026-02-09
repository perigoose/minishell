/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 16:56:11 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/07 12:56:30 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// https://github.com/copilot/c/76aa6f9d-298c-469a-8aa8-f17aaaf3490e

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

t_ast	*parse_and_or()
{
	t_ast	left;

	left = parse_pipeline();
}

t_ast	*parse_expression(t_token tokens)
{
	return parse_and_or();
}
