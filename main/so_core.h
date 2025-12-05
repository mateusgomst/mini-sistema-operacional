/*
 * so_core.h - Definições de estruturas, constantes e protótipos.
 */

#ifndef SO_CORE_H
#define SO_CORE_H

#include <pthread.h>
#include <time.h>

// --- Estruturas de Dados ---

// Configurações lidas do arquivo
typedef struct {
    int intervalo_sensor; // Tempo em segundos entre leituras
    int hora_ativacao;    // Minuto do dia para ativação automática (0-1439)
    int hora_desativacao; // Minuto do dia para desativação automática (0-1439)
} SystemConfig;

// Estado compartilhado do sistema (Memória Compartilhada)
typedef struct {
    int armado;     // 0 = Desarmado, 1 = Armado
    int alerta;     // 0 = Normal, 1 = DISPARADO
    int disparos;   // Contador de disparos de alarme
    time_t alerta_timestamp; // Timestamp do último disparo
    pthread_mutex_t mutex; // Proteção para acesso concorrente
} SystemState;

// --- Variáveis Globais (acessíveis pelos módulos) ---
extern SystemConfig sys_config;
extern SystemState sys_state;
extern int sistema_rodando;

// --- Protótipos de Funções ---

// tarefas.c
void* task_monitor(void* arg);
void task_interface();
int carregar_config(const char* arquivo, SystemConfig* config);

// logger.c
void logger_init();
void logger_destroy();
void logger_log(const char* mensagem); // Produtor
void* task_logger(void* arg);          // Consumidor

#endif