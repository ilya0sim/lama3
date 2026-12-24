CC = gcc
CFLAGS ?= -std=c17 -O2 -Wall -Wextra -Wpedantic
PROGRAM_OBJECTS = Main.o stack.o sort.o file_io.o
BENCHMARK_OBJECTS = benchmark.o stack.o sort.o

.PHONY: all run clean
all: program.exe benchmark.exe

program.exe: $(PROGRAM_OBJECTS)
	$(CC) $(LDFLAGS) $(PROGRAM_OBJECTS) $(LDLIBS) -o $@

benchmark.exe: $(BENCHMARK_OBJECTS)
	$(CC) $(LDFLAGS) $(BENCHMARK_OBJECTS) $(LDLIBS) -o $@

Main.o: Main.c stack.h sort.h file_io.h
benchmark.o: benchmark.c stack.h sort.h
stack.o: stack.c stack.h
sort.o: sort.c stack.h sort.h
file_io.o: file_io.c file_io.h stack.h

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: program.exe
	.\program.exe

clean:
	@for %%f in (Main.o benchmark.o stack.o sort.o file_io.o program.exe benchmark.exe) do @if exist %%f del /Q %%f
