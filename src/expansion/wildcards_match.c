#include "minishell.h"

int	match_pattern(char *pattern, char *str)
{
	char	*p_back;
	char	*s_back;

	p_back = NULL;
	s_back = NULL;
	while (*str)
	{
		if (*pattern == *str)
		{
			pattern++;
			str++;
		}
		else if (*pattern == '*')
		{
			p_back = pattern++;
			s_back = str;
		}
		else if (p_back)
		{
			pattern = p_back + 1;
			str = ++s_back;
		}
		else
			return (0);
	}
	while (*pattern == '*')
		pattern++;
	return (*pattern == '\0');

}
