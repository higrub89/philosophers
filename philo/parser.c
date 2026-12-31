/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhiguita <rhiguita@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 17:32:50 by rhiguita          #+#    #+#             */
/*   Updated: 2025/11/02 16:56:31 by rhiguita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_valid_number(const char *s)
{
	int	digit;

	digit = 0;
	while (*s == ' ' || (*s >= 9 && *s <= 13))
		s++;
	if (*s == '+' || *s == '-')
		s++;
	while (*s)
	{
		if (*s >= '0' && *s <= '9')
			digit = 1;
		else
			return (0);
		s++;
	}
	return (digit);
}

static int	parse_pos_long(const char *s, long max, long *out)
{
	long	val;

	if (!is_valid_number(s))
		return (display_error("Argument contains invalid characters"), 0);
	val = ft_atol(s);
	if (val <= 0 || val > max)
		return (display_error("Argument out of valid range"), 0);
	*out = val;
	return (1);
}

static int	parse_pos_int(const char *s, int max, int *out)
{
	long	val;

	if (!parse_pos_long(s, (long)max, &val))
		return (0);
	*out = (int)val;
	return (1);
}

int	parse_args(t_sim *sim, int ac, char **av)
{
	if (ac < 5 || ac > 6)
		return (display_error("Incorrect number of arguments"), 0);
	if (!parse_pos_int(av[1], MAX_PHILOS, &sim->num_philos)
		|| !parse_pos_long(av[2], INT_MAX, &sim->time_to_die)
		|| !parse_pos_long(av[3], INT_MAX, &sim->time_to_eat)
		|| !parse_pos_long(av[4], INT_MAX, &sim->time_to_sleep))
		return (0);
	if (ac == 6)
	{
		if (!parse_pos_int(av[5], INT_MAX, &sim->num_meals_to_eat))
			return (0);
	}
	else
		sim->num_meals_to_eat = -1;
	return (1);
}
