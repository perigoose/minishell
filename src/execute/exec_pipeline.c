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

static void	execute_pipe_child(int prev_pipe_read, t_list *cmd_list, int *pipefd, t_shell *shell)
{
	t_cmd	*cmd;

	sig_setup_child_signals();
	if (prev_pipe_read != -1)
	{
		if (dup2(prev_pipe_read, STDIN_FILENO) == -1)
			perror("dup2");
		close(prev_pipe_read);
	}
	if (cmd_list->next)
	{
		close(pipefd[0]);
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
			perror("dup2");
		close(pipefd[1]);
	}
	cmd = (t_cmd *)cmd_list->content;
	expand_argv(cmd, shell);
	if (!split_assigns(cmd))
		exit (1);
	// NOTE: Pour `a=1 echo b`, bash assigne a=1 temporairement puis exécute echo b.
	// Pour un minishell classique, si is_pure_assignment est faux, on passe directement à la commande.
	// L'assignation est alors traitée comme un argument invalide de la commande.
	// Si tu veux supporter les environnements temporaires, il faudra créer une fonction qui "décale" les assignations au début du argv pour trouver la vraie commande).
	//
	// what if there is a command after the assignement ????
	// on exit quand meme ?
	// lucas du futur: bah ce serait pas un pure assignement mec....
	// par contre il faut qu'on gere les commandes + assignement en effet
	if (!apply_assigns_to_env(&shell->env, cmd->assigns))
		exit (1);
	if (cmd->assigns && (!cmd->argv || !cmd->argv[0]))
		exit(0);
	// TODO: il faudra decaler argv ici si on a `a=1 cmd` pour aller a la commande
	if (is_builtin(cmd->argv[0]))
		exit(exec_builtin_parent(cmd, shell));
	executor_child(cmd, shell);
}

// TODO: Re-check the journey of the different fds in my head (with the fd table)
int	exec_pipeline(t_node *node, t_shell *shell)
{
	t_list	*cmd_list;
	int		prev_pipe_read;
	int		status;
	int		pipefd[2];
	pid_t	pid;

	cmd_list = NULL;
	prev_pipe_read = -1;
	status = 0;
	collect_cmds(node, &cmd_list);
	while (cmd_list)
	{
		if (cmd_list->next)
			if (pipe(pipefd) == -1)
				perror("pipe");
		pid = fork();
		if (pid == -1)
			perror("fork");
		if (pid == 0)
			execute_pipe_child(prev_pipe_read, cmd_list, pipefd, shell);
		if (prev_pipe_read != -1)
			close(prev_pipe_read);
		if (cmd_list->next)
		{
			close(pipefd[1]);
			prev_pipe_read = pipefd[0];
		}
		cmd_list = cmd_list->next;
	}
	sig_sigint_ignore();
	waitpid(pid, &status, 0);
	while (wait(NULL) > 0)
		continue ;
	sig_setup_parent_signals();
	return (handle_child_status(status));
}
