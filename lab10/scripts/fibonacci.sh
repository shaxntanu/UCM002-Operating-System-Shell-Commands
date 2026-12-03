#!/usr/bin/env bash
set -euo pipefail

read -r -p "Enter the number of terms (0-93): " terms
if [[ ! $terms =~ ^[0-9]{1,2}$ ]]; then
    printf '%s\n' "Enter a whole number from 0 to 93." >&2
    exit 1
fi
terms=$((10#$terms))
if (( terms > 93 )); then
    printf '%s\n' "Enter a whole number from 0 to 93." >&2
    exit 1
fi

first=0
second=1
printf 'Fibonacci series: '
for ((i = 0; i < terms; i++)); do
    printf '%s' "$first"
    if (( i + 1 < terms )); then
        printf ' '
        previous=$first
        first=$second
        if (( i + 2 < terms )); then
            second=$((previous + second))
        fi
    fi
done
printf '\n'
