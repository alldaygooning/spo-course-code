#!/bin/bash
read -r a b
sum=0
for ((i = a; i <= b; i++)); do
    sum=$((sum + i))
done
echo $sum
