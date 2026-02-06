/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 16:56:11 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/06 17:08:09 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// () > && || > | > redirections > mots

// typedef struct s_ast
// {
// 	t_token_type	type;
// 	struct s_ast	*left;
// 	struct s_ast	*right;
// 	char			*cmd;
// 	// t_cmd			*payload;
// }	t_ast;

// AST *parse_and_or(void)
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
