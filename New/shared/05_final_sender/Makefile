#!/bin/bash


CF= -c -Wextra -Wall
DF= -DDEBUG

src_files= $(shell ls ./*.c)
obj_files= $(src_files:.c =.o)

sender: $(obj_files)
	gcc -o  sender $(obj_files) $(DF)

%.o: %.c $(shell ls ./*.h)
	$(CC) $(CF) $(DF) $<

	
