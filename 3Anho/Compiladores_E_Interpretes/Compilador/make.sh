#!/bin/bash

flex dlang.l
gcc -g *.c -o main -Wall
chmod +x main