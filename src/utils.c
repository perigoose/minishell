#include "minishell.h"

// TODO: Add to libft ?
char	*ft_char_to_str(char c)
{
	char	*str;

	str = malloc(2);
	if (!str)
		return (NULL);
	str[0] = c;
	str[1] = '\0';
	return (str);
}

void	free_array(char **array)
{
	char	**tmp_array;

	if (!array)
		return ;
	tmp_array = array;
	while (*array)
	{
		free(*array);
		array++;
	}
	free(tmp_array);
}
