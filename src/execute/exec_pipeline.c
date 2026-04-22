/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipeline.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 10:57:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/02 12:56:12 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	collect_cmds(t_node *node, t_list **cmd_list)
{
	if (!node)
		return ;
	if (node->type == NODE_PIPE)
	{
		collect_cmds(node->left, cmd_list);
		collect_cmds(node->right, cmd_list);
	}
	if (node->type == NODE_CMD)
		ft_lstadd_back(cmd_list, ft_lstnew(node->cmd));
}

static void	setup_pipe_fds(int prev_read, int *pipefd, int has_next)
{
	if (prev_read != -1)
	{
		if (dup2(prev_read, STDIN_FILENO) == -1)
			perror("dup2");
		close(prev_read);
	}
	if (has_next)
	{
		close(pipefd[0]);
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
			perror("dup2");
		close(pipefd[1]);
	}
}

static void	cleanup_pipe_fds(int prev_read, int *pipefd, int has_pipe)
{
	if (prev_read != -1)
		close(prev_read);
	if (has_pipe)
	{
		close(pipefd[0]);
		close(pipefd[1]);
	}
}

static void	dispatch_pipe_cmd(t_cmd *cmd, t_shell *shell)
{
	expand_argv(cmd, shell);
	if (!split_assigns(cmd))
		exit (1);
	// TODO: pourquoi il me rechange mon code ici
	// if (cmd->assigns && (!cmd->argv || !cmd->argv[0]))
	// 	exit(0);
	if (!cmd->argv || !cmd->argv[0])
	{
		// TODO: on ne check pas la failure ici?
		apply_assigns_to_env(&shell->env, cmd->assigns, 0);
		exit(0);
	}
	if (is_builtin(cmd->argv[0]))
	{
		if (!apply_assigns_to_env(&shell->env, cmd->assigns, 0))
			// TODO: pas de message d'erreur ici?
			exit (1);
		exit(exec_builtin_parent(cmd, shell));
	}
	// TODO: ici on exporte les variables ??
	if (!apply_assigns_to_env(&shell->env, cmd->assigns, 1))
		exit (1);
	executor_child(cmd, shell);
}

// TODO: review assign logic
// TODO: il propose le nom node au lieu de cmds, pourquoi ?
static void	execute_pipe_child(int prev_read, t_list *cmds, int *pipefd, t_shell *shell)
{
	sig_setup_child_signals();
	setup_pipe_fds(prev_read, pipefd, cmds->next != NULL);
	dispatch_pipe_cmd((t_cmd *)cmds->content, shell);
}

// TODO: idem pour node vs cmds ici
static int	fork_pipe_cmd(t_list *cmds, int *prev_read, int *pipefd, t_shell *shell)
{
	pid_t	pid;

	if (cmds->next && pipe(pipefd) == -1)
		return (cleanup_pipe_fds(*prev_read, NULL, 0), err_perror("pipe", shell));
	pid = fork();
	if (pid == -1)
		return (cleanup_pipe_fds(*prev_read, pipefd, !cmds->next), err_perror("pipe", shell));
	if (pid == 0)
		execute_pipe_child(*prev_read, cmds, pipefd, shell);
	if (*prev_read != -1)
		close(*prev_read);
	if (cmds->next)
	{
		close(pipefd[1]);
		*prev_read = pipefd[0];
	}
	return (pid);
}

// TODO: Re-check the journey of the different fds in my head (with the fd table)
// TODO: cmds ou cmd_list?
// TODO: prev_read au lieu de prev_read?
int	exec_pipeline(t_node *node, t_shell *shell)
{
	t_list	*cmds;
	int		prev_read;
	int		pipefd[2];
	pid_t	last_pid;
	int		status;

	cmds = NULL;
	prev_read = -1;
	last_pid = -1;
	collect_cmds(node, &cmds);
	while (cmds)
	{
		last_pid = fork_pipe_cmd(cmds, &prev_read, pipefd, shell);
		if (last_pid == -1)
			return (ft_lstclear(&cmds, NULL), 1);
		cmds = cmds->next;
	}
	sig_sigint_ignore();
	waitpid(last_pid, &status, 0);
	while (wait(NULL) > 0)
		continue ;
	sig_setup_parent_signals();
	return (handle_child_status(status));
}
