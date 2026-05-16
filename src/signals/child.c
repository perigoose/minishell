/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 06:49:42 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 15:24:34 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	sigint_hdc_handler(int signal)
{
	(void)signal;
	g_signal = 2;
	close(STDIN_FILENO);
}

void	sig_setup_hdc_signals(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = sigint_hdc_handler;
	sigaction(SIGINT, &sa, NULL);
}

void	sig_setup_child_signals(void)
{
	sig_sigint_default();
	sig_sigquit_default();
}
