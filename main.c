#include "codexion.h"

void	ft_error(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s2 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return (*s1 - *s2);
}

int	ft_atoi(const char *ptr)
{
	int		sign;
	long	res;

	sign = 1;
	res = 0;
	while (*ptr == 32 || (*ptr >= 9 && *ptr <= 13))
		ptr++;
	if (*ptr == '-' || *ptr == '+')
		sign = (*ptr++ == '-') ? -1 : 1;
	while (*ptr >= '0' && *ptr <= '9')
		res = res * 10 + (*ptr++ - 48);
	return ((int)(res * sign));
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
