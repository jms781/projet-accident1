all : exe

main.o : main.c year_data.h age_data.h crash_data.h
	gcc -o main.o -c main.c

year_data.o : year_data.c year_data.h
	gcc -o year_data.o -c year_data.c

age_data.o : age_data.c age_data.h
	gcc -o age_data.o -c age_data.c

crash_data.o : crash_data.c crash_data.h
	gcc -o crash_data.o -c crash_data.c

exe : year_data.o age_data.o crash_data.o main.o
	gcc *.o -o exe

clean :
	rm exe
	rm *.o
