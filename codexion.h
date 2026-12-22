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

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <pthread.h>
# include <time.h>
# include <string.h>
# include <sys/time.h>

typedef struct inputs_struct{
    int nb_coders;
    int nb_dongles;
    int time_to_burnout;
    int time_to_compile;
    int time_to_debug;
    int time_to_refactor;
    int nb_cmpls_required;
    int dongle_cooldown;
    char * scheduler;
} inputs;

typedef struct info_shared{

    inputs argument;
    long init_time;
    int stop;
    pthread_mutex_t stop_mutex;
    pthread_mutex_t showmutex;
}shared;

typedef struct info_coder coder;

typedef struct info_dongle{
    pthread_mutex_t dongle;
    pthread_cond_t cond;
    long available_at;
    int             in_use;
    long            ticket;
    int             nb_waiting;
    coder          *queue[2];
    long            key[2];
} dongle;

typedef struct info_coder{
    int id;
    pthread_t coder;
    long lst_compile;
    int nb_ofcompile;
    pthread_mutex_t data_mutex;
    dongle *left;
    dongle *right;
    shared *sh;
} coder;

int parsing(inputs* arguments, char** str_inputs);
int test2int(char* s1);
int ft_atoi0(char *arg);
int is_stopped(shared *sh);
long get_time_ms(void);
long timestamp(shared *sh);
void print_log(coder *c, char *msg);
int init_shared(shared *sh, inputs arguments);
int init_coders(coder *coders, dongle *dongles, shared *sh);
int init_dongles(dongle *dongles, int nb);
void *routine(void *arg);
int take_dongles(coder *c);
void release_dongles(coder *c);
int compiles_done(coder *c);
void *monitor_routine(void *arg);
void enqueue(dongle *d, coder *c);
void dequeue(dongle *d, coder *c);
int is_head(dongle *d, coder *c);
int take_dongle(coder *c, dongle *d);
void release_dongles(coder *c);

#endif
