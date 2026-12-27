/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:29:07 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/09 15:52:10 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

typedef struct inputs_struct
{
	int						nb_coders;
	int						nb_dongles;
	int						time_to_burnout;
	int						time_to_compile;
	int						time_to_debug;
	int						time_to_refactor;
	int						nb_cmpls_required;
	int						dongle_cooldown;
	char					*scheduler;
}							t_inputs;

typedef struct info_shared
{
	t_inputs				argument;
	long					init_time;
	int						stop;
	pthread_mutex_t			stop_mutex;
	pthread_mutex_t			showmutex;
}							t_shared;

typedef struct info_coder	t_coder;

typedef struct info_dongle
{
	pthread_mutex_t			dongle;
	pthread_cond_t			cond;
	long					available_at;
	int						in_use;
	long					ticket;
	int						nb_waiting;
	t_coder					*queue[2];
	long					key[2];
}							t_dongle;

typedef struct info_coder
{
	int						id;
	pthread_t				coder;
	long					lst_compile;
	int						nb_ofcompile;
	pthread_mutex_t			data_mutex;
	t_dongle				*left;
	t_dongle				*right;
	t_shared				*sh;
}							t_coder;

int							parsing(t_inputs *arguments, char **str_inputs);
int							test2int(char *s1);
int							ft_atoi0(char *arg);
int							is_stopped(t_shared *sh);
long						get_time_ms(void);
long						timestamp(t_shared *sh);
void						print_log(t_coder *c, char *msg);
int							init_shared(t_shared *sh, t_inputs arguments);
int							init_coders(t_coder *coders, t_dongle *dongles,
								t_shared *sh);
int							init_dongles(t_dongle *dongles, int nb);
void						*routine(void *arg);
int							take_dongles(t_coder *c);
void						release_dongles(t_coder *c);
int							compiles_done(t_coder *c);
void						*monitor_routine(void *arg);
void						enqueue(t_dongle *d, t_coder *c);
void						dequeue(t_dongle *d, t_coder *c);
int							is_head(t_dongle *d, t_coder *c);
int							take_dongle(t_coder *c, t_dongle *d);
void						release_dongles(t_coder *c);
void						set_stop(t_shared *sh);

#endif
