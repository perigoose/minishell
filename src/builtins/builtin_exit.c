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

// c'est pas juste un genre de ft_atoll ? Si oui, prendre dans ma libft (ou push_swap)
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

int	builtin_exit(t_shell *shell, char **argv)
{
	long long	status;

	if (shell->is_interactive)
		ft_putendl_fd("exit", 1);
	// Dans quels cas a-t-on !argv[1] ?
	if (!argv || !argv[1])
	{
		shell->running = 0;
		return (shell->exit_status);
	}
	if (parse_exit_status(argv[1], &status))
	{
		ft_putstr_fd("mish: exit: ", 2);
		ft_putstr_fd(argv[1], 2);
		ft_putendl_fd(": numeric argument required", 2);
		shell->running = 0;
		return (2);
	}
	if (argv[2])
	{
		ft_putendl_fd("mish: exit: too many arguments", 2);
		return (2);
	}
	shell->running = 0;
	// Un peu clumsy car je reassigne shell->exit_status dans le frame appelant
	shell->exit_status = (unsigned char)status;
	return (shell->exit_status);
}
