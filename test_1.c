/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmagoudi <tmagoudi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:29:24 by tmagoudi          #+#    #+#             */
/*   Updated: 2026/12/09 15:29:34 by tmagoudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "codexion.h"

int primes[10] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29};


pthread_mutex_t mutex;

void* routine(void *arg)
{   
    sleep(1);
    pthread_mutex_lock(&mutex);
    int index = *(int *)arg;
    int sum = 0;
    int i = 0;
    while(i < 5)
    {
        sum += primes[index + i];
        i++;
    }
    printf("local sum %d\n", sum);
    *(int*)arg = sum;
    pthread_mutex_unlock(&mutex);
    return arg;
}

int main(){
    pthread_t th[2];
    int i = 0;

    while (i < 2)
    {
        int *a = malloc(sizeof(int));
        *a = i * 5;
        if(pthread_create(&th[i], NULL, &routine, a))
            return i;
        printf("Pthread %d has started\n", i);
        i++;
    }
    i = 0;
    int GlobalSum = 0;
    while(i <  2)
    {
        int* r;
        if (pthread_join(th[i], (void**)&r))
            return i;
        printf("Pthread %d has finished execution\n", i);
        i++;
        GlobalSum+= *r;
        free(r);
    }
    printf("GlobalSum : %d\n", GlobalSum);
    return 0;
}