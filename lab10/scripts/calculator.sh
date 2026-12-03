#!/usr/bin/env bash
set -euo pipefail

read -r -p "Choose: 1) Add  2) Subtract  3) Multiply  4) Divide: " choice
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

case "$choice" in
    1) result=$((first + second)); symbol='+' ;;
    2) result=$((first - second)); symbol='-' ;;
    3) result=$((first * second)); symbol='*' ;;
    4)
        if (( second == 0 )); then
            printf '%s\n' "Cannot divide by zero." >&2
            exit 1
        fi
        result=$((first / second))
        symbol='/'
        ;;
    *)
        printf '%s\n' "Choose 1, 2, 3, or 4." >&2
        exit 1
        ;;
esac

printf '%d %s %d = %d\n' "$first" "$symbol" "$second" "$result"
