/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:09:35 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/04 15:09:35 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Expand + write a single heredoc line.
// Caller frees `line`. Returns 1 OK, 0 on malloc fail.
static int	write_one_hdc_line(char *line, t_redir *redir, int fd, t_sh *sh)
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

// Reads heredoc body until delimiter or EOF.
// Increments sh->line_number live for each consumed line (body + delim).
// In interactive mode this runs in the child: increments are local, fine
// for the eof warning, then discarded on child exit.
// Returns 1 on success (delim or EOF), 0 on malloc fail.
int	read_hdc(t_redir *redir, int fd, t_sh *sh, char *(*fn)(void))
{
	char	*line;

	while (1)
	{
		line = fn();
		if (!line)
			return (err_heredoc_eof(sh, redir), 1);
		sh->line_nb++;
		if (!ft_strcmp(line, redir->file))
			return (free(line), 1);
		if (!write_one_hdc_line(line, redir, fd, sh))
			return (free(line), 0);
		free(line);
	}
}

// Builds "/tmp/.mish_hd_<pid>_<counter>" using libft helpers.
static char	*build_tempfile_path(int counter)
{
	char	*pid_str;
	char	*cnt_str;
	char	*tmp;

	pid_str = ft_itoa(getpid());
	cnt_str = ft_itoa(counter);
	if (!pid_str || !cnt_str)
		return (free(pid_str), free(cnt_str), NULL);
	tmp = ft_strjoinfree("/tmp/.mish_hdc_", pid_str, S2);
	tmp = ft_strjoinfree(tmp, "_", S1);
	return (ft_strjoinfree(tmp, cnt_str, BOTH));
}

// Anonymous tempfile pattern: open W + open R + unlink.
// Two opens give two independent file descriptors with separate
// offsets (write_fd grows the file, read_fd stays at offset 0).
// O_RDWR with a single fd cannot work: shared offset, lseek() not
// allowed to rewind after writes. unlink() makes the file invisible
// in the filesystem -> auto-cleanup on close or crash.
//
// The retry loop is purely defensive: O_EXCL only fails if another
// process squats the path (race with attacker). In normal use, the
// first iteration succeeds because unlink() frees the path right
// after the previous heredoc.
int	create_hdc_tempfile(int *write_fd, int *read_fd)
{
	int		i;
	char	*path;

	i = 0;
	while (i < 100)
	{
		path = build_tempfile_path(i);
		if (!path)
			return (0);
		*write_fd = open(path, O_CREAT | O_EXCL | O_WRONLY, 0600);
		if (*write_fd != -1)
		{
			*read_fd = open(path, O_RDONLY);
			unlink(path);
			free(path);
			if (*read_fd == -1)
				return (close(*write_fd), 0);
			return (1);
		}
		free(path);
		i++;
	}
	return (0);
}
