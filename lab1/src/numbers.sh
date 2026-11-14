#!/bin/bash

echo -n > "numbers.txt"
for i in $(seq 1 ${1:-150})
do
    rnd=$(od -An -N1 -tu1 /dev/urandom)
    echo $rnd >> "numbers.txt"
done