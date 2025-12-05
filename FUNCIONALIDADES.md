# Mini SO de Alarme - Funcionalidades

Este sistema simula um núcleo de alarme residencial, integrando conceitos de processos, concorrência, sincronização e uso de arquivos.

## Funcionalidades Principais

### 1. Monitoramento Automático de Sensores
- Uma thread periódica simula a leitura de sensores de movimento.
- Se o sistema estiver armado, há uma chance de disparo do alarme.
- Simula também falhas de leitura de sensor (registradas no log).

### 2. Ativação/Desativação Automática
- O sistema pode ser armado/desarmado automaticamente com base em horários configurados no arquivo `config.txt`.
- Horários são definidos em minutos desde meia-noite.

### 3. Interface de Usuário (Menu Textual)
- Permite visualizar o estado atual do sistema (armado/desarmado, alerta, número de disparos).
- Permite executar comandos:
  - Armar/desarmar/resetar o sistema.
  - Teste manual de sensores.
  - Acionar botão de pânico.
  - Encerrar o sistema.

### 4. Teste Manual de Sensores
- Simula manualmente a ativação dos sensores.
- Quando selecionado no menu, verifica se o sistema está armado.
- Se estiver armado, realiza um teste com 50% de chance de disparar o alarme.
- Se disparar, ativa o alerta, incrementa o contador de disparos e registra no log.
- Se não disparar, informa que os sensores estão limpos.
- Se o sistema estiver desarmado, exibe mensagem de erro.

### 5. Botão de Pânico
- Permite ao usuário disparar o alarme imediatamente, independente do estado do sistema.
- Arma o sistema e ativa o alerta.

### 6. Desativação Automática do Alerta
- O alerta é desativado automaticamente após 10 segundos do disparo.

### 7. Registro em Log
- Todos os eventos importantes são registrados em `data/sistema.log`.
- Inclui disparos, comandos do usuário, erros de sensor, ativação/desativação automática.

### 8. Configuração via Arquivo
- Parâmetros como intervalo de leitura e horários de ativação/desativação são lidos de `data/config.txt`.

## Resumo do Fluxo

- O sistema inicia desarmado.
- Pode ser armado manualmente ou automaticamente pelo horário.
- Sensores são monitorados periodicamente.
- Usuário pode testar sensores manualmente ou acionar pânico.
- Todos os eventos relevantes são registrados em log.

## Arquivos Relacionados

- `main.c`, `tasks.c`, `logger.c`, `so_core.h`: Código-fonte principal.
- `data/config.txt`: Arquivo de configuração.
- `data/sistema.log`: Arquivo de log gerado automaticamente.

---
