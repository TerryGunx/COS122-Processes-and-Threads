all: matrix_calc

matrix_calc: main.o Matrix.o task1_processes.o task1_threads.o task1_printstatus.o
	g++ -std=c++11 -o matrix_calc main.o Matrix.o task1_processes.o task1_threads.o task1_printstatus.o -pthread

main.o: main.cpp Matrix.h
	g++ -std=c++11 -c main.cpp

Matrix.o: Matrix.cpp Matrix.h
	g++ -std=c++11 -c Matrix.cpp

task1_processes.o: task1_processes.cpp Matrix.h
	g++ -std=c++11 -c task1_processes.cpp

task1_threads.o: task1_threads.cpp Matrix.h
	g++ -std=c++11 -c task1_threads.cpp

task1_printstatus.o: task1_printstatus.cpp Matrix.h
	g++ -std=c++11 -c task1_printstatus.cpp

run: matrix_calc
	./matrix_calc

clean:
	rm -f *.o matrix_calc temp_row_*.txt