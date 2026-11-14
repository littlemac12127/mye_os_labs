#!/bin/bash

gcc -c "revert_string.c" -o "revert_string.o"
ar r "librevertstring.a" "./revert_string.o"
gcc "main.c" -o "static_app.exe" -L . -lrevertstring

rm "revert_string.o"
rm "librevertstring.a"

