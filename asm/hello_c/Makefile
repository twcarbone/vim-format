hello.s: hello.c
	gcc -S -masm=intel $< -o - | expand -t 4 > $@
