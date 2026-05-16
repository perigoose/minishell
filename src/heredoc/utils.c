/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:09:35 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 15:20:06 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*build_tempfile_path(void)
{
	char	*pid_str;
	char	*path;

	pid_str = ft_itoa(getpid());
	if (!pid_str)
		return (NULL);
	path = ft_strjoinfree("/tmp/.mish_hdc_", pid_str, S2);
	return (path);
}

int	create_hdc_tempfile(int *wfd, int *rfd)
{
	char	*path;

	path = build_tempfile_path();
	if (!path)
		return (0);
	*wfd = open(path, O_CREAT | O_EXCL | O_WRONLY, 0600);
	if (*wfd == -1)
		return (free(path), 0);
	*rfd = open(path, O_RDONLY);
	unlink(path);
	free(path);
	if (*rfd == -1)
		return (close(*wfd), 0);
	return (1);
}

static int	write_hdc_line(char *line, t_redir *redir, int fd, t_sh *sh)
{
	char	*expanded;

	if (redir->is_eof_quoted)
		return (ft_putendl_fd(line, fd), 1);
	expanded = expander(line, sh);
	if (!expanded)
		return (0);
	ft_putendl_fd(expanded, fd);
	free(expanded);
	return (1);
}

int	read_hdc(t_redir *redir, int fd, t_sh *sh, char *(*read_fn)(void))
{
	int		start_line_nb;
	char	*line;

	start_line_nb = sh->line_nb;
	while (1)
	{
		line = read_fn();
		if (!line)
		{
			if (g_signal)
				return (0);
			return (err_heredoc_eof(redir, start_line_nb, sh));
		}
		sh->line_nb++;
		if (!ft_strcmp(line, redir->file))
			return (free(line), 1);
		if (!write_hdc_line(line, redir, fd, sh))
			return (free(line), 0);
		free(line);
	}
}
