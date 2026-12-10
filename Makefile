/*all : crashtech

year_data.o : src/year_data.c include/year_data.h
	gcc -c src/year_data.c -Iinclude -o year_data.o

ligne_year.o : src/ligne_year.c include/year_data.h include/lire_fichier.h
	gcc -c src/ligne_year.c -Iinclude -o ligne_year.o

age_data.o : src/age_data.c include/age_data.h
	gcc -c src/age_data.c -Iinclude -o age_data.o

ligne_age.o : src/ligne_age.c include/age_data.h include/lire_fichier.h
	gcc -c src/ligne_age.c -Iinclude -o ligne_age.o

crash_data.o : src/crash_data.c include/crash_data.h
	gcc -c src/crash_data.c -Iinclude -o crash_data.o

ligne_crash.o : src/ligne_crash.c include/crash_data.h include/lire_fichier.h
	gcc -c src/ligne_crash.c -Iinclude -o ligne_crash.o

lire_fichier.o : src/lire_fichier.c include/lire_fichier.h include/year_data.h include/age_data.h include/crash_data.h
	gcc -c src/lire_fichier.c -Iinclude -o lire_fichier.o

main.o : src/main.c include/lire_fichier.h include/year_data.h include/age_data.h include/crash_data.h
	gcc -c src/main.c -Iinclude -o main.o
crashtech: main.o year_data.o ligne_year.o age_data.o ligne_age.o crash_data.o ligne_crash.o lire_fichier.o
	gcc -o crashtech*/

CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude -MMD -MP
TARGET  = crashtech

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=obj/%.o)
DEP = $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

obj/%.o: src/%.c | obj
	$(CC) $(CFLAGS) -c $< -o $@

obj:
	mkdir -p obj

clean:
	rm -rf obj $(TARGET)

.PHONY: all clean

-include $(DEP)
