#include <locale.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>




pthread_mutex_t mutex_pacjeci_w_poczekalni = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_lekarz = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_lekarz   = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_pacjenci   = PTHREAD_COND_INITIALIZER;
int pacjeci_w_poczekalni=0;
int pacjeci[3];
int po_wizycie=0;


void get_time(char * time_string){
    time_t mytime = time(NULL);
    char * time_str = ctime(&mytime);
    time_str[strlen(time_str)-1] = '\0';
    strcpy(time_string,time_str);
}


void* lekarz(void* arg){
    char* time_string=malloc(sizeof(char)*32);

    while(1){
        pthread_mutex_lock(&mutex_lekarz);
        while (pacjeci_w_poczekalni<3) {
            pthread_cond_wait(&cond_lekarz, &mutex_lekarz);
        }

        pthread_mutex_unlock(&mutex_lekarz);

        get_time(time_string);
        printf("[%s] Lekarz: budzę się\n",time_string);
        printf("[%s] Lekarz: konsultuję pacjentów %i, %i, %i\n",time_string, pacjeci[0], pacjeci[1], pacjeci[2]);
        int konsultacja = 2+rand()%3;
        sleep(konsultacja);

        get_time(time_string);
        printf("[%s] Lekarz: zasypiam\n",time_string);
        pthread_mutex_lock(&mutex_pacjeci_w_poczekalni);
        pacjeci_w_poczekalni=0;
        po_wizycie+=3;
        pthread_cond_broadcast(&cond_pacjenci);
        pthread_mutex_unlock(&mutex_pacjeci_w_poczekalni);
    }
}


void* pacjent(void* arg)
{
    int* id = (int*) arg;
	//signal(SIGUSR1, handle_thread);

    char* time_string=malloc(sizeof(char)*32);
    get_time(time_string);

    int spacer = 2+rand()%4;
    printf("[%s] Pacjent(%i): Ide do szpitala, bede za %i s\n",time_string, *id, spacer);

    sleep(spacer);

	while (1)
	{
        pthread_mutex_lock(&mutex_pacjeci_w_poczekalni);
        if(pacjeci_w_poczekalni<3){
            pacjeci[pacjeci_w_poczekalni]=*id;
            pacjeci_w_poczekalni+=1;
            get_time(time_string);
            printf("[%s] Pacjent(%i): czeka %i pacjentów na lekarza\n",time_string, *id, pacjeci_w_poczekalni);
            if(pacjeci_w_poczekalni==3){
                get_time(time_string);
                printf("[%s] Pacjent(%i): budzę lekarza\n",time_string, *id);
                pthread_mutex_lock(&mutex_lekarz);
                pthread_cond_broadcast(&cond_lekarz);
                pthread_mutex_unlock(&mutex_lekarz);
            }

            

            while (pacjeci_w_poczekalni>0) {
                pthread_cond_wait(&cond_pacjenci, &mutex_pacjeci_w_poczekalni);
            }
            pthread_mutex_unlock(&mutex_pacjeci_w_poczekalni);
            
            printf("[%s] Pacjent(%i): kończę wizytę\n",time_string, *id);
            break;
        }
        else{
            pthread_mutex_unlock(&mutex_pacjeci_w_poczekalni);
        }

        int spacer = 2+rand()%4;
        get_time(time_string);
        printf("[%s] Pacjent(%i): za dużo pacjentów, bede za %i s\n",time_string, *id, spacer);
        sleep(spacer);
    }
}

int main(int argc, char **argv)
{
	if(argc!=2){
		perror("Wrong number of arguments");
		exit(1);
	}

    srand(time(NULL));

	int n_pacjentow=atoi(argv[1]);

    pthread_t *threads=malloc(sizeof(pthread_t)*n_pacjentow);
    pthread_t thread_l;
    int *ids=malloc(sizeof(int)*n_pacjentow);

    for(int i=0; i<n_pacjentow; i++){
        ids[i]=i;
        pthread_create(&threads[i],NULL,pacjent,&ids[i]);
    }
    pthread_create(&thread_l,NULL,lekarz,NULL);
    
    while(n_pacjentow-po_wizycie>=3){
        sleep(1);
    }
    sleep(1);
    if(n_pacjentow-po_wizycie>0){
        printf("NIE DA SIĘ OBSŁUŻYĆ WIĘCEJ PACJENTÓW\n");
    }
    else{
        printf("NIE DA SIĘ OBSŁUŻYĆ WIĘCEJ PACJENTÓW (WSZYSCY PACJENCI OBSŁUŻENI)\n");
    }

	return 0;
}
