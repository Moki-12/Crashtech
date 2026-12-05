all : crashtech

year_data.o : "src/1°) year_data.c" include/year_data.h           //year_data.o : src/year_data.c include/year_data.h
    gcc -c "src/1°) year_data.c" -Iinclude -o year_data.o                 //gcc -c src/year_data.c -Iinclude -o year_data.o


ligne_year.o : "src/1°) ligne_year.c" include/year_data.h include/lire_fichier.h
	gcc -c "src/1°) ligne_year.c" -Iinclude -o ligne_year.o

age_data.o : "src/2°) age_data.c" include/age_data.h
	gcc -c "src/2°) age_data.c" -Iinclude -o age_data.o

ligne_age.o : "src/2°) ligne_age.c" include/age_data.h include/lire_fichier.h
	gcc -c "src/2°) ligne_age.c" -Iinclude -o ligne_age.o

crash_data.o : "src/3°) crash_data.c" include/crash_data.h
	gcc -c "src/3°) crash_data.c" -Iinclude -o crash_data.o

ligne_crash.o : "src/3°) ligne_crash.c" include/crash_data.h include/lire_fichier.h
	gcc -c "src/3°) ligne_crash.c" -Iinclude -o ligne_crash.o

lire_fichier.o : src/lire_fichier.c include/lire_fichier.h include/year_data.h include/age_data.h include/crash_data.h
	gcc -c src/lire_fichier.c -Iinclude -o lire_fichier.o

main.o : src/main2.c include/lire_fichier.h include/year_data.h include/age_data.h include/crash_data.h
	gcc -c src/main2.c -Iinclude -o main.o

crashtech : main.o lire_fichier.o year_data.o ligne_year.o age_data.o ligne_age.o crash_data.o ligne_crash.o
	gcc main.o lire_fichier.o year_data.o ligne_year.o age_data.o ligne_age.o crash_data.o ligne_crash.o -o crashtech
