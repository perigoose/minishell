/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:05:54 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/15 12:21:36 by sthirry          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	function(int test)
{
	int	i;

	i = 0;
	while (test != 15 && i <= 15)
		i++;
	return (i);
}

int	main(void)
{
	int	i;

	i = 14;
	function(i);
	return (0);
}
