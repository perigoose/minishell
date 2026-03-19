/* ************************************************************************** */
/*																			  */
/*														  :::	   ::::::::   */
/*	 signals.c											:+:		 :+:	:+:   */
/*													  +:+ +:+		  +:+	  */
/*	 By: lrussier <lrussier@student.42belgium.be>	+#+  +:+	   +#+		  */
/*												  +#+#+#+#+#+	+#+			  */
/*	 Created: 2026/02/27 12:00:53 by lrussier		   #+#	  #+#			  */
/*	 Updated: 2026/02/27 12:00:53 by lrussier		  ###	########.fr		  */
/*																			  */
/* ************************************************************************** */

#include "minishell.h"

int	handle_child_status(int status)
{
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
			ft_putstr_fd("\n", 2);
		else if (WTERMSIG(status) == SIGQUIT)
			ft_putstr_fd("Quit: 3\n", 2);
		return (128 + WTERMSIG(status));
	}
	return (WEXITSTATUS(status));
}

static void	sigint_handler(int signal)
{
	(void)signal;
	g_signal = 2;
	write(1, "\n", 1);
    rl_free_line_state();
    rl_cleanup_after_signal();
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	sig_sigint_ignore(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_IGN;
	sigaction(SIGINT, &sa, NULL);
}

void	sig_sigquit_ignore(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &sa, NULL);
}

void	sig_sigint_shell(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sigint_handler;
	sigaction(SIGINT, &sa, NULL);
}

void	sig_sigint_default(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_DFL;
	sigaction(SIGINT, &sa, NULL);
}

void	sig_sigquit_default(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_DFL;
	sigaction(SIGQUIT, &sa, NULL);
}
void	sig_setup_parent_signals(void)
{
	sig_sigint_shell();
	sig_sigquit_ignore();
}

void	sig_setup_child_signals(void)
{
	sig_sigint_default();
	sig_sigquit_default();
}
