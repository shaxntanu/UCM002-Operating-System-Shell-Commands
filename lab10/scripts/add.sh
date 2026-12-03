#!/usr/bin/env bash
set -euo pipefail

read -r -p "Enter the first integer (up to 9 digits): " first
read -r -p "Enter the second integer (up to 9 digits): " second

if [[ ! $first =~ ^-?[0-9]{1,9}$ || ! $second =~ ^-?[0-9]{1,9}$ ]]; then
    printf '%s\n' "Enter whole numbers with at most 9 digits and an optional leading minus sign." >&2
    exit 1
fi

to_decimal() {
    local value=$1
    local sign=1
    if [[ $value == -* ]]; then
        sign=-1
        value=${value#-}
    fi
    printf '%d' "$((sign * 10#$value))"
}

first=$(to_decimal "$first")
second=$(to_decimal "$second")
sum=$((first + second))
printf 'Sum = %d\n' "$sum"
