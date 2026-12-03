#!/usr/bin/env bash
set -euo pipefail

read -r -p "Enter the first string: " first
read -r -p "Enter the second string: " second

if [[ "$first" == "$second" ]]; then
    printf '%s\n' "Both strings are equal."
else
    printf '%s\n' "The strings are different."
fi
