/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 11:34:08 by sthirry           #+#    #+#             */
/*   Updated: 2026/03/03 13:09:23 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// LUCAS
// NOTE: exit() has to handle custom exit codes ("exit 42")
// int	builtin_exit(void)
// {
// 	ft_putstr_fd("exit\n", 2);
// 	exit(0);
// }

static int	parse_exit_status(char *str, long long *result)
{
	int			sign;
	long long	n;

	sign = 1;
	n = 0;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	if (!*str)
		return (1);
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (1);
		if (n > LL_MAX / 10 || (n == LL_MAX / 10 && (*str - '0') > 7))
			return (1);
		n = n * 10 + (*str - '0');
		str++;
	}
	*result = n * sign;
	return (0);
}

// FIX: This segfaults on ctrl-D
int	builtin_exit(t_shell *shell, char **argv)
{
	long long	status;

	ft_printf("exit\n");
	if (!argv[1])
	{
		shell->running = 0;
		return (shell->exit_status);
	}
	if (parse_exit_status(argv[1], &status))
	{
		ft_printf("minishell: exit: %s: numeric argument required\n", \
				argv[1]);
		shell->running = 0;
		shell->exit_status = 255;
		return (255);
	}
	if (argv[2])
	{
		ft_printf("minishell: exit: too many arguments\n");
		shell->exit_status = 1;
		return (1);
	}
	shell->running = 0;
	shell->exit_status = (unsigned char)status;
	return (shell->exit_status);
}
