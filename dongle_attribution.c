/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/09 18:59:45 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	wait_1ms(t_dongle *d)
{
	struct timeval	tv;
	struct timespec	ts;

	gettimeofday(&tv, NULL);
	ts.tv_sec = tv.tv_sec;
	ts.tv_nsec = (tv.tv_usec + 1000) * 1000;
	if (ts.tv_nsec >= 1000000000)
	{
		ts.tv_sec++;
		ts.tv_nsec -= 1000000000;
	}
	pthread_cond_timedwait(&d->cond, &d->dongle, &ts);
}

int	take_dongle(t_coder *c, t_dongle *d)
{
	pthread_mutex_lock(&d->dongle);
	enqueue(d, c);
	while (!is_stopped(c->sh) && (d->in_use || get_time_ms() < d->available_at
			|| !is_head(d, c)))
		wait_1ms(d);
	dequeue(d, c);
	if (is_stopped(c->sh))
	{
		pthread_cond_broadcast(&d->cond);
		pthread_mutex_unlock(&d->dongle);
		return (0);
	}
	d->in_use = 1;
	pthread_mutex_unlock(&d->dongle);
	print_log(c, "has taken a dongle");
	return (1);
}

void	release_dongle(t_coder *c, t_dongle *d)
{
	pthread_mutex_lock(&d->dongle);
	d->in_use = 0;
	d->available_at = get_time_ms() + c->sh->argument.dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->dongle);
}

int	take_dongles(t_coder *c)
{
	t_dongle	*first;
	t_dongle	*second;

	first = c->left;
	second = c->right;
	if (second < first)
	{
		first = c->right;
		second = c->left;
	}
	if (!take_dongle(c, first))
		return (0);
	if (first == second)
	{
		while (!is_stopped(c->sh))
			usleep(500);
		release_dongle(c, first);
		return (0);
	}
	if (!take_dongle(c, second))
	{
		release_dongle(c, first);
		return (0);
	}
	return (1);
}

void	release_dongles(t_coder *c)
{
	release_dongle(c, c->left);
	release_dongle(c, c->right);
}
