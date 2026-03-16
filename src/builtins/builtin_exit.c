/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 11:34:08 by sthirry           #+#    #+#             */
/*   Updated: 2026/03/10 15:47:53 by lrussier         ###   ########.fr       */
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
	max_value = LLONG_MAX + (sign < 0);
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (FAILURE);
		if (nb > (max_value - (*str - '0') / 10))
			return (FAILURE);
		nb = nb * 10 + (*str - '0');
		str++;
	}
	*exit_status = (unsigned char)(nb * sign);
	return (SUCCESS);
}

static int	err_exit_numeric_argument(char *arg, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
	{
		ft_putstr_fd("line ", 2);
		ft_putstr_fd(ft_itoa(shell->line_number), 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putstr_fd("exit: ", 2);
	ft_putstr_fd(arg, 2);
	ft_putendl_fd(": numeric argument required", 2);
	return (2);
}

static int	err_exit_too_many_arguments(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
	{
		ft_putstr_fd("line ", 2);
		ft_putstr_fd(ft_itoa(shell->line_number), 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putstr_fd("exit: too many arguments", 2);
	return (2);
}

int	builtin_exit(t_shell *shell, char **argv)
{
	long long	status;

	if (shell->is_interactive)
		ft_putendl_fd("exit", 2);
	// CHECK: Dans quels cas a-t-on !argv[1] ?
	if (!argv || !argv[1])
	{
		shell->running = 0;
		// CHECK: est-ce vraiment l'exit status qu'il faut renvoyer ici?
		return (shell->exit_status);
	}
	if (parse_exit_status(argv[1], &status) == FAILURE)
		return(err_exit_numeric_argument(argv[1], shell));
	if (argv[2])
		return(err_exit_too_many_arguments(shell));
	shell->running = 0;
	return (status);
}
