/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exp_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:20:55 by sthirry           #+#    #+#             */
/*   Updated: 2026/02/25 16:43:43 by sthirry          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	is_var_char(char c)
{
	if (ft_isalnum(c) || c == '_')
		return (1);
	return (0);
}

char	*append_char(char *s, char c)
{
	char	*new;
	int		len;

	len = ft_strlen(s);
	new = malloc(len + 2);
	if (!new)
		return (NULL);
	ft_strlcpy(new, s, len + 1);
	new[len] = c;
	new[len + 1] = '\0';
	free(s);
	return (new);
}

char	*append_str(char *s1, char *s2)
{
	char	*new;

	if (!s2)
		return (s1);
	new = ft_strjoin(s1, s2);
	free(s1);
	return (new);
}

void	expand_argv(char **argv, t_shell *shell)
{
	int		i;
	char	expanded;

	i = 0;
	while (argv && argv[i])
	{
		expanded = exp_str(argv[i], shell);
		free(argv[i]);
		argv[i] = expanded;
		i++;
	}
}
