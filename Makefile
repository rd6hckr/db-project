CC = gcc
CFLAGS = -Wall -g -Iinclude
TARGET = bin/dbview

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, obj/%.o, $(SRC))

.PHONY: all clean run setup

all: setup $(TARGET)

setup:
	@mkdir -p obj bin

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

obj/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj/*.o bin/* *.db

# Ejecuta una prueba completa con datos ficticios
run: all
	@echo "Creando base de datos con datos de prueba..."
	./$(TARGET) -f ./dummy.db -n
	./$(TARGET) -f ./dummy.db -a "John Doe,123 Maple St,40"
	./$(TARGET) -f ./dummy.db -a "Jane Smith,456 Oak Ave,35"
	./$(TARGET) -f ./dummy.db -a "Alice Wonder,789 Pine Rd,45"
	@echo "\nListando empleados de prueba:"
	./$(TARGET) -f ./dummy.db -l