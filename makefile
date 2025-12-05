# Makefile Inteligente (Estrutura Organizada)
# Estrutura esperada:
#   ./Makefile       (Este arquivo)
#   ./main/          (Códigos fonte: .c e .h)
#   ./bin/           (Executável gerado)
#   ./data/          (Arquivos de log e config)

CC = gcc
CFLAGS = -Wall -pthread
SRCDIR = main
BINDIR = bin
DATADIR = data

# Objetos intermediários (ficam na raiz durante a compilação)
OBJ = main.o tasks.o logger.o

# Alvo principal: cria pastas e compila
all: folders $(BINDIR)/mini_so copy_config

# 1. Regra para criar pastas se não existirem
folders:
	@mkdir -p $(BINDIR)
	@mkdir -p $(DATADIR)

# 2. Regra para compilar e colocar o executável na pasta bin
$(BINDIR)/mini_so: $(OBJ)
	$(CC) -o $(BINDIR)/mini_so $(OBJ) $(CFLAGS)

# 3. Regra para garantir que o config.txt exista em data
copy_config:
	@if [ ! -f $(DATADIR)/config.txt ]; then \
		echo "intervalo=3" > $(DATADIR)/config.txt; \
		echo "Arquivo $(DATADIR)/config.txt criado automaticamente."; \
	fi

# Compilação dos objetos (buscando fontes na pasta main/)
main.o: $(SRCDIR)/main.c $(SRCDIR)/so_core.h
	$(CC) -c $(SRCDIR)/main.c $(CFLAGS)

tasks.o: $(SRCDIR)/tasks.c $(SRCDIR)/so_core.h
	$(CC) -c $(SRCDIR)/tasks.c $(CFLAGS)

logger.o: $(SRCDIR)/logger.c $(SRCDIR)/so_core.h
	$(CC) -c $(SRCDIR)/logger.c $(CFLAGS)

# Limpeza geral
clean:
	rm -f *.o
	rm -rf $(BINDIR) $(DATADIR)