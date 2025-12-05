# Relatório - Mini SO de Alarme Residencial

## 1. Descrição do Sistema

Este projeto implementa um mini sistema operacional em espaço de usuário para controle de um sistema de alarme residencial. O sistema simula sensores de movimento, modos ARMADO/DESARMADO, disparo de alarme, registro de eventos em log e interface de comandos via linha de comando.

## 2. Arquitetura do Mini SO

O núcleo do sistema é composto por três tarefas principais, implementadas como threads:

- **Monitoramento de Sensores:** Thread periódica que simula leituras de sensores e dispara o alarme conforme eventos.
- **Logger:** Thread de serviço que registra eventos importantes em arquivo de log, usando o padrão produtor-consumidor.
- **Interface de Usuário:** Executada na thread principal, apresenta um menu textual para comandos e visualização do estado.

### Comunicação e Sincronização

- **Memória Compartilhada:** Estruturas globais protegidas por mutex para garantir consistência do estado do sistema.
- **Fila Circular:** Utilizada para comunicação entre módulos e registro de mensagens de log.
- **Mutex:** Protege acesso concorrente ao estado do sistema e à fila de log.
- **Variável de Condição:** Sincroniza o logger para aguardar novas mensagens.

### Escalonamento

- **Cooperativo:** Threads devolvem o controle usando `sleep` para simular periodicidade e evitar uso excessivo de CPU.

## 3. Descrição dos Arquivos

- `main.c`: Inicializa o sistema, configura threads e gerencia o ciclo de vida.
- `tasks.c`: Implementa monitoramento, interface e utilitários.
- `logger.c`: Implementa o sistema de log com fila circular.
- `so_core.h`: Define estruturas, variáveis globais e protótipos.
- `data/config.txt`: Arquivo de configuração (intervalo de sensores, horários de ativação/desativação).
- `data/sistema.log`: Arquivo de log gerado automaticamente.
- `FUNCIONALIDADES.md`: Documentação das funcionalidades.

## 4. Principais Decisões de Projeto

- **Simplicidade e Robustez:** Uso de mutex para evitar condições de corrida e garantir integridade do estado.
- **Modularidade:** Separação clara entre monitoramento, interface e serviço de log.
- **Configuração Flexível:** Parâmetros lidos de arquivo externo para facilitar testes e ajustes.
- **Registro Detalhado:** Todos os eventos relevantes são registrados em log para facilitar diagnóstico.

## 5. Dificuldades Encontradas e Possíveis Melhorias

### Dificuldades
- Sincronização correta entre threads para evitar inconsistências.
- Garantir que mensagens importantes sejam exibidas antes do painel reaparecer.
- Simulação realista de sensores e falhas.

### Possíveis Melhorias
- Adicionar mais tipos de sensores (porta, janela, etc.).
- Implementar níveis de prioridade para eventos (ex: pânico).
- Adicionar modo diagnóstico ou histórico detalhado de eventos.
- Interface gráfica ou comunicação via socket para múltiplos usuários.

## 6. Execução

Para compilar e executar:

```sh
como exec

make

./bin/mini_so
```

---

**Grupo:**  
Nome dos Alunos: Mateus Gomes Teixeira, Gabriel José, Adriano Siqueira 

Data: 05/12/2025

---