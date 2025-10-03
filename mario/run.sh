nasm -f elf64 -o wave.o wave.asm
gcc -o mario mario.c wave.o -lm
./mario