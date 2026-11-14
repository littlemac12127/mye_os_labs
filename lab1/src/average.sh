#!/bin/bash

sum=0
for item in "$@"; do
    sum=$((sum + item))
done

avg=$((sum / $#))
echo "Среднее арифметическое: $avg"