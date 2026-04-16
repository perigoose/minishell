#include "minishell.h"

int	is_pure_assignement(t_cmd *cmd)
{
	int	i;

	if (!cmd || !cmd->argv || !cmd->argv[0])
		return (0);
	i = 0;
	while (cmd->argv[i])
	{
		if (!ft_strchr(cmd->argv[i], '=') || !is_valid_identifier(cmd->argv[i]))
			return (0);
		i++;
	}
	return (1);
}

void	exec_pure_assignements(t_cmd *cmd, t_shell *shell)
{
	int		i;
	int		j;
	char	*key;
	char	*value;

	i = 0;
	while (cmd->argv[i])
	{
		j = 0;
		while (cmd->argv[i][j] != '=')
			j++;
		key = ft_substr(cmd->argv[i], 0, j);
		value = ft_strdup(cmd->argv[i] + j + 1);
		set_env_var(&shell->env, key, value, 0);
		free(key);
		free(value);
		i++;
	}
}
