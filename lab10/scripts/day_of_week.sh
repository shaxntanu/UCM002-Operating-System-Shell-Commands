#!/usr/bin/env bash
set -euo pipefail

read -r -p "Enter a number from 1 to 7: " day
case "$day" in
    1) printf '%s\n' "Monday" ;;
    2) printf '%s\n' "Tuesday" ;;
    3) printf '%s\n' "Wednesday" ;;
    4) printf '%s\n' "Thursday" ;;
    5) printf '%s\n' "Friday" ;;
    6) printf '%s\n' "Saturday" ;;
    7) printf '%s\n' "Sunday" ;;
    *) printf '%s\n' "Enter a number from 1 to 7." >&2; exit 1 ;;
esac
