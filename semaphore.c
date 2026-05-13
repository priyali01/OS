// Single Lane Bridge using Semaphores

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t bridge;

void *north(void *arg)
{
    int id = *(int *)arg;

    printf("North Farmer %d wants to cross\n", id);

    sem_wait(&bridge);

    printf("North Farmer %d is crossing\n", id);
    sleep(2);

    printf("North Farmer %d crossed the bridge\n", id);

    sem_post(&bridge);

    return NULL;
}

void *south(void *arg)
{
    int id = *(int *)arg;

    printf("South Farmer %d wants to cross\n", id);

    sem_wait(&bridge);

    printf("South Farmer %d is crossing\n", id);
    sleep(2);

    printf("South Farmer %d crossed the bridge\n", id);

    sem_post(&bridge);

    return NULL;
}

int main()
{
    pthread_t n[3], s[3];

    int id[3] = {1, 2, 3};

    sem_init(&bridge, 0, 1);

    for(int i=0;i<3;i++)
        pthread_create(&n[i], NULL, north, &id[i]);

    for(int i=0;i<3;i++)
        pthread_create(&s[i], NULL, south, &id[i]);

    for(int i=0;i<3;i++)
        pthread_join(n[i], NULL);

    for(int i=0;i<3;i++)
        pthread_join(s[i], NULL);

    sem_destroy(&bridge);

    return 0;
}

// Cigarette Smokers Problem using Semaphores

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

sem_t agent;
sem_t tobacco;
sem_t paper;
sem_t matchs;

void *agent_fun(void *arg)
{
    int ch;

    while(1)
    {
        sem_wait(&agent);

        ch = rand() % 3;

        if(ch == 0)
        {
            printf("\nAgent puts Paper and Match\n");
            sem_post(&tobacco);
        }
        else if(ch == 1)
        {
            printf("\nAgent puts Tobacco and Match\n");
            sem_post(&paper);
        }
        else
        {
            printf("\nAgent puts Tobacco and Paper\n");
            sem_post(&matchs);
        }

        sleep(1);
    }
}

void *smoker_tobacco(void *arg)
{
    while(1)
    {
        sem_wait(&tobacco);

        printf("Smoker with Tobacco makes cigarette\n");
        sleep(1);

        printf("Smoker with Tobacco smokes\n");

        sem_post(&agent);
    }
}

void *smoker_paper(void *arg)
{
    while(1)
    {
        sem_wait(&paper);

        printf("Smoker with Paper makes cigarette\n");
        sleep(1);

        printf("Smoker with Paper smokes\n");

        sem_post(&agent);
    }
}

void *smoker_match(void *arg)
{
    while(1)
    {
        sem_wait(&matchs);

        printf("Smoker with Match makes cigarette\n");
        sleep(1);

        printf("Smoker with Match smokes\n");

        sem_post(&agent);
    }
}

int main()
{
    pthread_t a, t, p, m;

    sem_init(&agent, 0, 1);
    sem_init(&tobacco, 0, 0);
    sem_init(&paper, 0, 0);
    sem_init(&matchs, 0, 0);

    pthread_create(&a, NULL, agent_fun, NULL);

    pthread_create(&t, NULL, smoker_tobacco, NULL);

    pthread_create(&p, NULL, smoker_paper, NULL);

    pthread_create(&m, NULL, smoker_match, NULL);

    pthread_join(a, NULL);

    return 0;
}

// Limiting Concurrent Server Connections using Semaphores

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t connections;

void *client(void *arg)
{
    int id = *(int *)arg;

    printf("Client %d trying to connect\n", id);

    sem_wait(&connections);

    printf("Client %d connected\n", id);

    sleep(3);

    printf("Client %d disconnected\n", id);

    sem_post(&connections);

    return NULL;
}

int main()
{
    int n = 10;

    pthread_t t[n];

    int id[n];

    sem_init(&connections, 0, 3);

    for(int i=0;i<n;i++)
    {
        id[i] = i + 1;

        pthread_create(&t[i], NULL, client, &id[i]);
    }

    for(int i=0;i<n;i++)
        pthread_join(t[i], NULL);

    sem_destroy(&connections);

    return 0;
}