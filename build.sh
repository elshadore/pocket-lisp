#!/bin/sh
mkdir -p ./out/
cc -std=c89 -Wall -Wextra -Werror ./repl/main.c -o ./out/debug
