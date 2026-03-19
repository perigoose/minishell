/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_wildcards.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 16:52:40 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 16:52:40 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	expand_wildcards_in_cmd(t_cmd *cmd)
{
	int		i;
	int		j;
	char	**new_argv;
	char	**matches;
	char	**tmp;

	if (!cmd || !cmd->argv)
		return ;
	i = 0;
	new_argv = malloc(sizeof(char *));
	if (new_argv)
		new_argv[0] = NULL;
	while (cmd->argv[i])
	{
        // Chercher les matchs
		matches = get_wildcard_matches(cmd->argv[i]);
		// besoin ?
		if (!matches)
			// TODO: Gérer l'erreur d'allocation proprement dans ta vraie base
			break;
        // Décoder les résultats au cas où on a gardé le mot littéral
		j = 0;
		while (matches && matches[j])
			decode_stars(matches[j++]);
        // Concaténer dans le nouveau argv
		tmp = new_argv;
		new_argv = join_arrays(new_argv, matches);
		free_array(tmp);
		free_array(matches);
		i++;
	}
	free_array(cmd->argv);
	cmd->argv = new_argv;
}
