/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:39 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 14:00:16 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_exit_status(char *str, long long *status)
{
	int					sign;
	unsigned long long	max_value;
	unsigned long long	nb;

	sign = 1;
	if (*str == '-' || *str == '+')
		if (*str++ == '-')
			sign = -1;
	if (!*str)
		return (0);
	nb = 0;
	max_value = (unsigned long long)LLONG_MAX + (sign < 0);
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		if (nb > (max_value - (*str - '0')) / 10)
			return (0);
		nb = nb * 10 + *str++ - '0';
	}
	if (sign < 0)
		*status = -(long long)nb;
	else
		*status = (long long)nb;
	return (1);
}

int	my_exit(char **argv, t_sh *sh)
{
	long long	status;

	if (sh->is_interactive)
		ft_putendl_fd("exit", 2);
	if (!argv || !argv[1])
	{
		sh->is_running = 0;
		return (sh->exit_status);
	}
	if (!parse_exit_status(argv[1], &status))
		return (err_exit_numeric_argument(argv[1], sh));
	if (argv[2])
		return (err_exit_too_many_arguments(sh));
	sh->is_running = 0;
	return ((unsigned char)status);
}
