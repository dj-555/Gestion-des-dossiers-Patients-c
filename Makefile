CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
TARGET = main.exe

SRCS = src/main.c \
       src/utils/utils.c \
       src/core/base_memoire.c \
       src/ui/affichage.c \
       src/services/patient_service.c \
       src/services/fichier_service.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
