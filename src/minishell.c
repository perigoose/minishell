#include "minishell.h"

int	function(int test)
{
	int	i;

	i = 0;
	while (test != 15 && i <= 15)
		i++;
	return (i);
}

int	main(void)
{
	int	i;

	i = 14;
	function(i);
	return (0);
}
