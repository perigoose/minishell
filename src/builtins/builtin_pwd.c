#include "minishell.h"

int	builtin_pwd(t_shell *shell)
{
	char	cwd[4096];

	if (getcwd(cwd, sizeof(cwd)) == NULL)
	{
		perror("pwd");
		shell->exit_status = 1;
		return (1);
	}
	printf("%s\n", cwd);
	shell->exit_status = 0;
	return (0);
}
