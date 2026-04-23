/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_quotes.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:22:36 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 17:22:36 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Est-ce que c'est vraiment la bonne technique ?
// -> In-Band Signaling (ou Escaping interne)
// Bash fait exactement ça en interne :
// il convertit temporairement les caractères spéciaux protégés par des
// quotes en octets de contrôle (CTLESC),
// fait ses expansions, puis les re-transforme.
// C'est brillant car ça évite de complexifier l'algorithme de matching.

// TODO: a mettre en lien avec le fichier segments quotes?
void	encode_quoted_stars(t_segment *segment)
{
	int	i;

	while(segment)
	{
		if (segment->quote_type != UNQUOTED)
		{
			i = 0;
			while (segment->str[i])
			{
				if (segment->str[i] == '*')
					segment->str[i] = '\x01';
				i++;
			}
		}
		segment = segment->next;
	}
}

void	decode_stars(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return ;
	while(str[i])
	{
		if (str[i] == '\x01')
			str[i] = '*';
		i++;
	}
}
