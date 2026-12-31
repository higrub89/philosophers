/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhiguita <rhiguita@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 08:25:53 by rhiguita          #+#    #+#             */
/*   Updated: 2025/11/02 17:01:49 by rhiguita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_current_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
	{
		display_error("gettimeofday Failed");
		return (0);
	}
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	get_time_since(long start_time)
{
	return (get_current_time() - start_time);
}

void	precise_usleep(long time_in_ms, t_sim *sim)
{
	long	start_time;
	long	wake_up_time;

	if (time_in_ms <= 0)
		return ;
	start_time = get_current_time();
	if (start_time > LONG_MAX - time_in_ms)
		wake_up_time = LONG_MAX;
	else
		wake_up_time = start_time + time_in_ms;
	while (get_current_time() < wake_up_time)
	{
		if (sim_should_end(sim))
			break ;
		usleep(500);
	}
}
