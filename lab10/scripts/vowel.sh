#!/usr/bin/env bash
set -euo pipefail

read -r -p "Enter one character: " character
case "$character" in
    [aAeEiIoOuU]) printf '%s\n' "The character is a vowel." ;;
    [a-zA-Z]) printf '%s\n' "The character is a consonant." ;;
    *) printf '%s\n' "Enter exactly one English letter." >&2; exit 1 ;;
esac
