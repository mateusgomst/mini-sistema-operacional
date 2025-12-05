/*
 * main.c - Núcleo do Mini SO (Sistema de Alarme)
 * * ESTRUTURA DE DIRETÓRIOS:
 * . (Raiz)         -> main.c, tasks.c, logger.c, so_core.h, Makefile
 * ./bin            -> Executável (criado pelo make)
 * ./data           -> config.txt, sistema.log (criado pelo make/sistema)
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include "so_core.h"

// Instâncias globais
SystemConfig sys_config;
SystemState sys_state;
pthread_t thread_monitor, thread_logger;
int sistema_rodando = 1;

int main() {
    printf("--- Iniciando Mini SO de Alarme v2.0 ---\n");

    // 1. Carregar Configurações (Agora na pasta 'data')
    // O Makefile criará a pasta automaticamente antes de compilar
    if (carregar_config("data/config.txt", &sys_config) != 0) {
        printf("[AVISO] Erro ao ler 'data/config.txt'. Usando padroes (2s).\n");
        sys_config.intervalo_sensor = 2;
        sys_config.hora_ativacao = -1;
        sys_config.hora_desativacao = -1;
    } else {
        printf("Config carregada: Intervalo de sensores = %d segundos\n", sys_config.intervalo_sensor);
        if (sys_config.hora_ativacao >= 0 && sys_config.hora_desativacao > sys_config.hora_ativacao) {
            printf("Ativação automática: %02d:%02d\n", sys_config.hora_ativacao/60, sys_config.hora_ativacao%60);
            printf("Desativação automática: %02d:%02d\n", sys_config.hora_desativacao/60, sys_config.hora_desativacao%60);
        }
    }

    // 2. Inicializar Estado e Sincronização
    sys_state.armado = 0; // Desarmado
    sys_state.alerta = 0; // Sem alerta
    sys_state.disparos = 0;
    sys_state.alerta_timestamp = 0;
    pthread_mutex_init(&sys_state.mutex, NULL);
    
    logger_init(); // Inicializa o sistema de log

    // 3. Criar Tarefas (Threads)
    
    // Tarefa de Serviço (Logger) - Reativa
    if (pthread_create(&thread_logger, NULL, task_logger, NULL) != 0) {
        perror("Falha ao criar thread Logger");
        return 1;
    }

    // Tarefa de Monitoramento - Periódica
    if (pthread_create(&thread_monitor, NULL, task_monitor, NULL) != 0) {
        perror("Falha ao criar thread Monitor");
        return 1;
    }

    // Tarefa de Interface (Executada na thread principal)
    // O programa fica preso aqui até o usuário escolher sair
    task_interface();

    // 4. Encerramento
    sistema_rodando = 0;
    
    // Acorda o logger uma última vez para ele sair do loop
    logger_log("Sistema encerrando...");
    
    pthread_join(thread_monitor, NULL);
    pthread_join(thread_logger, NULL);

    logger_destroy();
    pthread_mutex_destroy(&sys_state.mutex);

    printf("--- Sistema Finalizado ---\n");
    return 0;
}