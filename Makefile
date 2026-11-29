CC = cc
all: build bin/parent bin/child
build:
	mkdir -p build bin
bin/parent: parent.c
	$(CC) -Wall parent.c -o bin/parent
bin/child: child.c
	$(CC) -Wall child.c -o bin/child
run: all
	./bin/parent
clean:
	rm -rf build bin
