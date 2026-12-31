/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhiguita <rhiguita@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 00:52:52 by rhiguita          #+#    #+#             */
/*   Updated: 2025/11/02 02:20:26 by rhiguita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	drop_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_status(philo, "has taken a fork", 0);
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork", 0);
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork", 0);
		pthread_mutex_lock(philo->right_fork);
		print_status(philo, "has taken a fork", 0);
	}
}

void	philo_eat(t_philo *philo)
{
	take_forks(philo);
	pthread_mutex_lock(&philo->sim->write_mutex);
	pthread_mutex_lock(&philo->sim->sim_mutex);
	if (philo->sim->simulation_should_end)
	{
		pthread_mutex_unlock(&philo->sim->sim_mutex);
		pthread_mutex_unlock(&philo->sim->write_mutex);
		drop_forks(philo);
		return ;
	}
	philo->last_meal_time = get_current_time();
	printf("%ld %d is eating\n",
		philo->last_meal_time - philo->sim->start_time, philo->id);
	philo->meals_eating++;
	pthread_mutex_unlock(&philo->sim->sim_mutex);
	pthread_mutex_unlock(&philo->sim->write_mutex);
	precise_usleep(philo->sim->time_to_eat, philo->sim);
	drop_forks(philo);
}

void	philo_sleep(t_philo *philo)
{
	if (sim_should_end(philo->sim))
		return ;
	print_status(philo, "is sleeping", 0);
	precise_usleep(philo->sim->time_to_sleep, philo->sim);
}

void	philo_think(t_philo *philo)
{
	long	think_time;

	if (sim_should_end(philo->sim))
		return ;
	print_status(philo, "is thinking", 0);
	if (philo->sim->num_philos % 2 == 1)
	{
		think_time = (philo->sim->time_to_eat * 2) - philo->sim->time_to_sleep;
		if (think_time > 0)
			precise_usleep(think_time / 2, philo->sim);
		else
			usleep(500);
	}
	else
		usleep(500);
}
