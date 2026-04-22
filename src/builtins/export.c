/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 18:31:46 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Valid identifiers are:
// "foo"
// "foo=bar"
// "foo="
int	is_valid_identifier(char *str)
{
	if (!str || !*str)
		return (0);
	if (!ft_isalpha(*str) && *str != '_')
		return (0);
	str++;
	while (*str && *str != '=')
	{
		if (!ft_isalnum(*str) && *str != '_')
			return (0);
		str++;
	}
	return (1);
}

static int	handle_export_arg(char *arg, t_shell *shell)
{
	if (!is_valid_identifier(arg))
		return (err_export_invalid_identifier(arg, shell));
	if (!parse_and_set_env_var(&shell->env, arg, 1))
		return (err_perror("export", shell));
	return (0);
}

int	my_export(char **argv, t_shell *shell)
{
	int	status;

	if (!argv[1])
		return (print_export(shell));
	argv++;
	status = 0;
	while (*argv)
		if (handle_export_arg(*argv++, shell))
			status = 1;
	return (status);
}
