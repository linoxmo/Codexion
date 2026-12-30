/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_attribution.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:59:23 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/30 19:38:03 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	wait_1ms(t_shared *sh)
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
	pthread_cond_timedwait(&sh->table_cond, &sh->table_mutex, &ts);
}

static int	ready(t_dongle *d, t_coder *c)
{
	return (!d->in_use && get_time_ms() >= d->available_at && is_head(d, c));
}

static int	reserve(t_coder *c)
{
	t_shared	*sh;
	int			ok;

	sh = c->sh;
	pthread_mutex_lock(&sh->table_mutex);
	enqueue(c->left, c);
	enqueue(c->right, c);
	while (!is_stopped(sh) && !(ready(c->left, c) && ready(c->right, c)))
		wait_1ms(sh);
	dequeue(c->left, c);
	dequeue(c->right, c);
	ok = !is_stopped(sh);
	if (ok)
	{
		c->left->in_use = 1;
		c->right->in_use = 1;
	}
	pthread_mutex_unlock(&sh->table_mutex);
	return (ok);
}

int	take_dongles(t_coder *c)
{
	if (c->left == c->right)
	{
		print_log(c, "has taken a dongle");
		while (!is_stopped(c->sh))
			usleep(500);
		return (0);
	}
	if (!reserve(c))
		return (0);
	print_log(c, "has taken a dongle");
	print_log(c, "has taken a dongle");
	return (1);
}

void	release_dongles(t_coder *c)
{
	long	t;

	pthread_mutex_lock(&c->sh->table_mutex);
	t = get_time_ms() + c->sh->argument.dongle_cooldown;
	c->left->in_use = 0;
	c->left->available_at = t;
	c->right->in_use = 0;
	c->right->available_at = t;
	pthread_cond_broadcast(&c->sh->table_cond);
	pthread_mutex_unlock(&c->sh->table_mutex);
}
