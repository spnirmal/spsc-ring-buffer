VPATH = src

all: bin/main

bin/main: obj/main.o obj/ring_buffer.o
	mkdir -p bin
	$(CC) $(CFLAGS) $^ -o $@

obj/%.o : %.c
	mkdir -p obj
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf bin obj

.PHONY: all clean
