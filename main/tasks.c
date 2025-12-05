/*
 * tasks.c - Implementação das tarefas de monitoramento, interface e utilitários.
 * Inclui: Monitoramento automático, Interface de Texto e Botão de Pânico.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include "so_core.h"

// --- Tarefa Periódica: Monitor de Sensores ---
void* task_monitor(void* arg) {
    logger_log("MONITOR: Tarefa iniciada.");

    while (sistema_rodando) {
        sleep(sys_config.intervalo_sensor);

        // --- Ativação/desativação automática ---
        time_t now = time(NULL);
        struct tm* tm_now = localtime(&now);
        int minutos = tm_now->tm_hour * 60 + tm_now->tm_min;

        pthread_mutex_lock(&sys_state.mutex);

        if (sys_config.hora_ativacao >= 0 && sys_config.hora_desativacao > sys_config.hora_ativacao) {
            if (minutos >= sys_config.hora_ativacao && minutos < sys_config.hora_desativacao) {
                if (!sys_state.armado) {
                    sys_state.armado = 1;
                    logger_log("AUTO: Sistema ARMADO automaticamente pelo horário.");
                }
            } else {
                if (sys_state.armado) {
                    sys_state.armado = 0;
                    sys_state.alerta = 0;
                    logger_log("AUTO: Sistema DESARMADO automaticamente pelo horário.");
                }
            }
        }

        // --- Desativação automática do alerta ---
        if (sys_state.alerta && difftime(now, sys_state.alerta_timestamp) > 10) {
            sys_state.alerta = 0;
            logger_log("AUTO: Alerta desativado automaticamente após 10s.");
        }

        // Só monitora se estiver armado
        if (sys_state.armado) {
            // Simula falha de leitura de sensor (5% de chance)
            if ((rand() % 100) < 5) {
                logger_log("ERRO: Falha na leitura do sensor!");
            } else {
                // Simula leitura de sensor (10% de chance de detectar movimento)
                int sensor_movimento = (rand() % 100) < 10; 
                if (sensor_movimento && !sys_state.alerta) {
                    sys_state.alerta = 1;
                    sys_state.disparos++;
                    sys_state.alerta_timestamp = now;
                    printf("\n!!! ALARME DISPARADO: Movimento detectado (Auto) !!!\n");
                    logger_log("ALARM: Movimento detectado pelo monitor automatico!");
                }
            }
        }
        pthread_mutex_unlock(&sys_state.mutex);
    }
    logger_log("MONITOR: Tarefa finalizada.");
    return NULL;
}

// --- Tarefa de Interface (Executada no main) ---
void task_interface() {
    int opcao = 0;
    logger_log("UI: Interface iniciada.");

    while (sistema_rodando) {
        printf("\nPAINEL DE CONTROLE\n");
        pthread_mutex_lock(&sys_state.mutex);
        printf("Estado: [%s] | Status: [%s] | Disparos: [%d]\n", 
               sys_state.armado ? "ARMADO" : "DESARMADO",
               sys_state.alerta ? "DISPARANDO!" : "Normal",
               sys_state.disparos);
        pthread_mutex_unlock(&sys_state.mutex);

        printf("1. Armar Sistema\n");
        printf("2. Desarmar/Resetar Sistema\n");
        printf("3. Teste Manual de Sensores\n");
        printf("4. BOTAO DE PANICO (Emergencia)\n");
        printf("5. Sair\n");
        printf("Comando: ");
        
        if (scanf("%d", &opcao) != 1) {
            while(getchar() != '\n'); // Limpa buffer se digitar letra
            continue;
        }

        switch (opcao) {
            case 1:
                pthread_mutex_lock(&sys_state.mutex);
                sys_state.armado = 1;
                pthread_mutex_unlock(&sys_state.mutex);
                logger_log("CMD: Sistema ARMADO pelo usuario.");
                printf(">> Sistema Armado!\n");
                sleep(2);
                break;

            case 2:
                pthread_mutex_lock(&sys_state.mutex);
                sys_state.armado = 0;
                sys_state.alerta = 0;
                pthread_mutex_unlock(&sys_state.mutex);
                logger_log("CMD: Sistema DESARMADO/RESETADO pelo usuario.");
                printf(">> Sistema Desarmado.\n");
                sleep(2);
                break;

            case 3:
                printf(">> Testando sensores manualmente...\n");
                pthread_mutex_lock(&sys_state.mutex);
                if (sys_state.armado) {
                    // 50% de chance no teste manual
                    if ((rand() % 100) < 50) {
                        sys_state.alerta = 1;
                        sys_state.disparos++;
                        sys_state.alerta_timestamp = time(NULL);
                        printf("\n!!! ALARME DISPARADO: Sensor Ativado no Teste !!!\n");
                        logger_log("ALARM: Disparo por teste manual.");
                        sleep(2);
                    } else {
                        printf(">> Sensores limpos.\n");
                        sleep(2);
                    }
                } else {
                    printf(">> ERRO: Arme o sistema antes de testar.\n");
                    sleep(2);
                }
                pthread_mutex_unlock(&sys_state.mutex);
                break;
            
            case 4:
                pthread_mutex_lock(&sys_state.mutex);
                sys_state.alerta = 1;
                sys_state.armado = 1;
                sys_state.disparos++;
                sys_state.alerta_timestamp = time(NULL);
                pthread_mutex_unlock(&sys_state.mutex);
                printf("\n!!! PANICO ACIONADO PELO USUARIO !!!\n");
                logger_log("URGENT: BOTAO DE PANICO ACIONADO!");
                sleep(2);
                break;

            case 5:
                return; // Encerra loop

            default:
                printf("Opcao invalida.\n");
        }
    }
}

// --- Utilitário: Carregar Configuração ---
int carregar_config(const char* arquivo, SystemConfig* config) {
    FILE* f = fopen(arquivo, "r");
    if (!f) return -1;

    // Inicializa valores padrão
    config->intervalo_sensor = 2;
    config->hora_ativacao = -1;
    config->hora_desativacao = -1;

    char linha[128];
    while (fgets(linha, sizeof(linha), f)) {
        if (sscanf(linha, "intervalo=%d", &config->intervalo_sensor) == 1) continue;
        if (sscanf(linha, "hora_ativacao=%d", &config->hora_ativacao) == 1) continue;
        if (sscanf(linha, "hora_desativacao=%d", &config->hora_desativacao) == 1) continue;
    }
    fclose(f);
    return 0;
}