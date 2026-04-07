/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:39 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 14:50:39 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_exit_status(char *str, long long *exit_status)
{
	int					sign;
	unsigned long long	max_value;
	unsigned long long	nb;

	sign = 1;
	if (*str == '-' || *str == '+')
		if (*str++ == '-')
			sign = -1;
	if (!*str)
		return (FAILURE);
	nb = 0;
	max_value = (unsigned long long)LLONG_MAX + (sign < 0);
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (FAILURE);
		if (nb > (max_value - (*str - '0')) / 10)
			return (FAILURE);
		nb = nb * 10 + (*str - '0');
		str++;
	}
	*exit_status = (long long)(nb * sign);
	return (SUCCESS);
}

static int	err_exit_numeric_argument(char *arg, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_dprintf(2, "exit: %s: numeric argument required\n", arg);
	return (2);
}

static int	err_exit_too_many_arguments(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_putendl_fd("exit: too many arguments", 2);
	return (2);
}

int	builtin_exit(t_shell *shell, char **argv)
{
	long long	status;

	if (shell->is_interactive)
		ft_putendl_fd("exit", 2);
	if (!argv || !argv[1])
	{
		shell->is_running = 0;
		return (shell->exit_status);
	}
	if (parse_exit_status(argv[1], &status) == FAILURE)
		return (err_exit_numeric_argument(argv[1], shell));
	if (argv[2])
		return (err_exit_too_many_arguments(shell));
	shell->is_running = 0;
	return ((unsigned char)status);
}
