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


void create_thread(inputs arguments, int *coders){
    int i;
    pthread_t th[arguments.nb_coders];

    i = 0;
}

long timestamp(shared *sh)
{
    return (get_time_ms() - sh->init_time);
}

void print_log(coder *c, char *msg)
{
    pthread_mutex_lock(&c->sh->showmutex);
    if (!is_stopped(c->sh))
        printf("%ld %d %s\n", timestamp(c->sh), c->id, msg);
    pthread_mutex_unlock(&c->sh->showmutex);
}