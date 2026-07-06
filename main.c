#include "codexion.h"

void	ft_error(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

char	*ft_strdup(const char *source)
{
	int		len;
	char	*tab;

	len = 0;
	while (source[len])
		len++;
	tab = malloc(len + 1);
	if (!tab)
		return (NULL);
	len = 0;
	while (source[len])
	{
		tab[len] = source[len];
		len++;
	}
	tab[len] = '\0';
	return (tab);
}

int	main(int argc, char **argv)
{
	t_config	args;
	t_simulation	sim;

	if (argc < 2)
		ft_error();
	parse_args(argc, argv, &args);
	sim.config = args;
	start_simulation(&sim);
	return (0);
}
