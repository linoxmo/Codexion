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

int ft_atoi0(char *arg){
    
    if (!atoi(arg)) {
        printf("%s\n",arg);
        printf("%d\n",strcmp(arg, "0"));
        if (!(strcmp(arg, "0"))){
            write(1, "hey\n", 4);
            return (0);
        }
    }
    return (1);
}

int is_stopped(shared *sh)
{
    int val;

    pthread_mutex_lock(&sh->stop_mutex);
    val = sh->stop;
    pthread_mutex_unlock(&sh->stop_mutex);
    return (val);
}

long get_time_ms(void){
    struct timeval  tv;

    if(gettimeofday(&tv, NULL) == -1)
        return (-1);
    return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}
