/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 12:00:53 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/27 12:00:53 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Not using the global variable correctly ? (https://42born2code.slack.com/archives/C04KYC9QCDQ/p1771457486898699)
// TODO: Fix double prompt issue with ^C  (https://42born2code.slack.com/archives/CMX2R5JSW/p1681215508224769) -> un pb sur un de mes forks?
// TEST: Test if SIGQUIT prints the Process Group (or is it just '^\Quit: 3')
void	handle_sigint(int sig)
{
	(void)sig;
	g_signal = 130;
	ft_putstr_fd("\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

int	handle_child_status(int status)
{
    if (WIFSIGNALED(status))
    {
        if (WTERMSIG(status) == SIGINT)
			// stderr ???
            ft_putstr_fd("\n", 2);
        else if (WTERMSIG(status) == SIGQUIT)
            ft_putstr_fd("Quit: 3\n", 2);
        g_signal = 128 + WTERMSIG(status);
        return (g_signal);
    }
    return (WEXITSTATUS(status));
}

void	set_up_parent_signals(void)
{
	struct	sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handle_sigint;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &sa, NULL);
}

void	set_up_child_signals(void)
{
	struct	sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_DFL;
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGQUIT, &sa, NULL);
}
