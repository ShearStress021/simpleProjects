target ?= main.asm

res: $(target)
	nasm -f elf64 $< -o hello.o

obj: hello.o
	ld $< -o res

run: clean res obj
	./res


clean:
	rm -rf res hello.o

.PHONY: obj run clean res



