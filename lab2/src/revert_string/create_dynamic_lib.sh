#!/bin/bash

gcc -c -fPIC "revert_string.c" -o "dyn_revert_string.o"
gcc -shared "dyn_revert_string.o" -o "libdynrevertstring.so"
gcc "main.c" -L. -l:libdynrevertstring.so -o "dynamic_app.exe"

rm "dyn_revert_string.o"
