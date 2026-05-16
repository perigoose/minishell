#include "minishell.h"

static int	build_envp_entry(char **envp, int i, t_env *env)
{
	char	*joined;

	joined = ft_strjoin(env->key, "=");
	if (!joined)
		return (0);
	envp[i] = ft_strjoin(joined, env->value);
	free(joined);
	if (!envp[i])
		return (0);
	return (1);
}

// Only exported variables with non-null values
char	**env_list_to_array(t_env *env)
{
	char	**envp;
	int		i;

	envp = ft_calloc(cnt_exported_env_var(env, 0) + 1, sizeof(char *));
	if (!envp)
		return (NULL);
	i = 0;
	while (env)
	{
		if (env->value && env->is_exported)
		{
			if (!build_envp_entry(envp, i, env))
				return (ft_arrfree(envp), NULL);
			i++;
		}
		env = env->next;
	}
	envp[i] = NULL;
	return (envp);
}
