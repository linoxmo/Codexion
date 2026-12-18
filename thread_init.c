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

int init_shared(shared *sh, inputs arguments){

    sh->argument = arguments;
    sh->init_time = get_time_ms();
    sh->stop = 0;
    pthread_mutex_t stop_mutex;
    if (pthread_mutex_init(&sh->stop_mutex, NULL) != 0)
        return (0);
    if (pthread_mutex_init(&sh->stop_mutex, NULL) != 0)
    {
        pthread_mutex_destroy(&sh->stop_mutex);
        return(0);
    }
    return (1);
}

int init_coders(coder *coders, dongle *dongles, shared *sh)
{
    int i;
    int nb;

    nb = sh->argument.nb_coders;
    i = 0;
    while (i < nb)
    {
        coders[i].id = i + 1;
        coders[i].lst_compile = sh->init_time;
        coders[i].nb_ofcompile = 0;
        coders[i].left = &dongles[i];
        coders[i].right = &dongles[(i + 1) % nb];
        coders[i].sh = sh;
        if (pthread_mutex_init(&coders[i].data_mutex, NULL) != 0)
            return (0);   // idem : nettoyage partiel à gérer
        i++;
    }
    return (1);
}

int init_dongles(dongle *dongles, int nb)
{
    int i;

    i = 0;
    while (i < nb)
    {
        if (pthread_mutex_init(&dongles[i].dongle, NULL) != 0)
            return (0);
        dongles[i].available_at = 0;
        i++;
    }
    return (1);
}