#!/bin/bash

bison -d parser.y
flex dlang.l
gcc -g *.c -o main -Wall -lm
chmod +x main