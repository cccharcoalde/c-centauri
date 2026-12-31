#!/usr/bin/env bash

if ! [ -x "$(command -v nc)" ]; then
  echo '[c0-view] netcat/nc is not installed. Install it first.' >&2
  exit 1
fi

if [ "$#" -eq 0 ]; then
  echo "No arguments given. Usage: $0 <arg>..." >&2
  exit 1
fi

if [ "$1" = "-h" ]; then
  echo "Usage: ./c0-start <service>"
  echo "---------------------------"
  echo "-h --> show this help message"
  echo "-v --> show version of c0-cmds"
  exit 0
fi

if [ "$1" = "-v" ]; then
  echo ">Centauri version 1.1P (PreRelease)"
  echo ">Made with love under the unlicense"
  exit 0
fi

echo "view $1" | nc -U /run/c0.sock