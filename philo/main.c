/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhiguita <rhiguita@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 00:53:45 by rhiguita          #+#    #+#             */
/*   Updated: 2025/11/03 17:24:20 by rhiguita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	cleanup(t_sim *sim)
{
	int	i;

	if (!sim)
		return ;
	i = 0;
	while (sim->forks && i < sim->forks_init)
	{
		pthread_mutex_destroy(&sim->forks[i]);
		i++;
	}
	if (sim->write_mutex_init)
		pthread_mutex_destroy(&sim->write_mutex);
	if (sim->sim_mutex_init)
		pthread_mutex_destroy(&sim->sim_mutex);
	free(sim->philos);
	free(sim->forks);
	sim->philos = NULL;
	sim->forks = NULL;
	sim->forks_init = 0;
	sim->write_mutex_init = 0;
	sim->sim_mutex_init = 0;
	sim->threads_created = 0;
}

int	main(int argc, char **argv)
{
	t_sim	sim;

	memset(&sim, 0, sizeof(t_sim));
	if (!parse_args(&sim, argc, argv))
		return (1);
	if (!init_simulation(&sim))
	{
		cleanup(&sim);
		return (1);
	}
	if (!start_simulation(&sim))
	{
		cleanup(&sim);
		return (1);
	}
	printf("-----Simulación Terminada-----\n");
	cleanup(&sim);
	return (0);
}
