/*
 * logger.c - Implementa o sistema de Log usando Produtor-Consumidor.
 * Salva os logs na pasta 'data/'.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "so_core.h"

#define QUEUE_SIZE 10

// Estrutura da Fila Circular
typedef struct {
    char messages[QUEUE_SIZE][256];
    int head;
    int tail;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t cond_data_available;
} LogQueue;

LogQueue log_queue;
FILE* log_file;

void logger_init() {
    log_queue.head = 0;
    log_queue.tail = 0;
    log_queue.count = 0;
    pthread_mutex_init(&log_queue.mutex, NULL);
    pthread_cond_init(&log_queue.cond_data_available, NULL);
    
    // Abre arquivo na pasta 'data' (certifique-se que a pasta existe via Makefile)
    log_file = fopen("data/sistema.log", "a");
    if (!log_file) {
        perror("Erro ao abrir 'data/sistema.log'. Verifique se a pasta 'data' existe");
    }
}

void logger_destroy() {
    pthread_mutex_destroy(&log_queue.mutex);
    pthread_cond_destroy(&log_queue.cond_data_available);
    if (log_file) fclose(log_file);
}

void logger_log(const char* mensagem) {
    pthread_mutex_lock(&log_queue.mutex);
    
    if (log_queue.count < QUEUE_SIZE) {
        strncpy(log_queue.messages[log_queue.tail], mensagem, 255);
        log_queue.tail = (log_queue.tail + 1) % QUEUE_SIZE;
        log_queue.count++;
        pthread_cond_signal(&log_queue.cond_data_available);
    } else {
        printf("[ERRO LOG] Fila cheia, mensagem perdida: %s\n", mensagem);
    }
    
    pthread_mutex_unlock(&log_queue.mutex);
}

void* task_logger(void* arg) {
    while (sistema_rodando || log_queue.count > 0) {
        pthread_mutex_lock(&log_queue.mutex);
        
        while (log_queue.count == 0 && sistema_rodando) {
            pthread_cond_wait(&log_queue.cond_data_available, &log_queue.mutex);
        }

        if (log_queue.count > 0) {
            char* msg = log_queue.messages[log_queue.head];
            
            if (log_file) {
                time_t now = time(NULL);
                char* time_str = ctime(&now);
                // Remove a quebra de linha padrão do ctime
                time_str[strlen(time_str)-1] = '\0';
                fprintf(log_file, "[%s] %s\n", time_str, msg);
                fflush(log_file);
            }
            
            log_queue.head = (log_queue.head + 1) % QUEUE_SIZE;
            log_queue.count--;
        }
        
        pthread_mutex_unlock(&log_queue.mutex);
    }
    return NULL;
}