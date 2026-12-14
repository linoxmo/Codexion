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
#include <bits/pthreadtypes.h>
#include <pthread.h>

int primes[10] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29};


pthread_mutex_t mutex;
pthread_mutex_t mutex_fuel;
pthread_cond_t condFuel;


int fuel = 0;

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

void *fuel_filling(void *arg){
    for (int i = 0; i <5 ; i++)
    {
    pthread_mutex_lock(&mutex_fuel);
    fuel += 60;
    printf("Filling fuel by %d\n", fuel);
    pthread_mutex_unlock(&mutex_fuel);
    pthread_cond_broadcast(&condFuel);
    sleep(1);
    }
    return arg;
}

void* car(void *arg){
    pthread_mutex_lock(&mutex_fuel);
    while(fuel < 40){
        printf("No fuel. Waiting... \n");
        pthread_cond_wait(&condFuel, &mutex_fuel);
    }
    fuel -= 40;
    printf("Here to get fuel, need %d\n", fuel);
    pthread_mutex_unlock(&mutex_fuel);
    return arg;
}

int main(){
    pthread_t th[2];
    pthread_mutex_init(&mutex_fuel, NULL);
    pthread_cond_init(&condFuel, NULL);
    int i = 0;

    while (i < 2)
    {
        if (i == 1) {
            if (pthread_create (&th[i], NULL, &fuel_filling, NULL) != 0){
                perror("failed to create thread");
            }
        } 
        else{
            if (pthread_create (&th[i], NULL, &car, NULL) != 0) {
                perror("Failed to create thread");
            }
        }
        i++;
    }
    i = 0;
    while (i < 2){
        if (pthread_join(th[i], NULL) != 0){
            perror("Failed to join thread");
        }
        i++;
    }
    pthread_mutex_destroy(&mutex_fuel);
    pthread_cond_destroy(&condFuel);
    /*  How to sum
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
    */
    return 0;
}