CC = gcc

OBJ = $(patsubst %.c, %.o, $(wildcard *.c))

inverted.exe : $(OBJ)
	gcc -o $@ $^
	
clean: 
	rm -f *.exe *.o