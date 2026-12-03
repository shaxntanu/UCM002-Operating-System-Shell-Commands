#!/usr/bin/env bash
set -euo pipefail

read -r -p "Enter an integer (up to 9 digits): " number
if [[ ! $number =~ ^-?[0-9]{1,9}$ ]]; then
    printf '%s\n' "Enter a whole number with at most 9 digits and an optional leading minus sign." >&2
    exit 1
fi

if [[ $number == -* ]]; then
    number=$((-10#${number#-}))
else
    number=$((10#$number))
fi

if (( number % 2 == 0 )); then
    printf '%s is even.\n' "$number"
else
    printf '%s is odd.\n' "$number"
fi
