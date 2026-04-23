#include "minishell.h"

int	exec_cmd(t_cmd *cmd, t_sh *sh)
{
	pid_t	pid;
	int		status;

	expand_argv(cmd, sh);
	if (cmd->argv && !split_assigns(cmd))
		return (1);
	if (cmd->assigns && (!cmd->argv || !cmd->argv[0]))
		return (exec_pure_assign(cmd, sh));
	if (cmd->argv && cmd->argv[0] && is_builtin(cmd->argv[0]))
		return (exec_builtin_parent(cmd, sh));
	pid = fork();
	if (pid == -1)
		return (err_perror("fork", sh));
	if (pid == 0)
		executor_child(cmd, sh);
	sig_sigint_ignore();
	waitpid(pid, &status, 0);
	sig_setup_parent_signals();
	return (handle_child_status(status));
}
