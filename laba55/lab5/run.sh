#!/bin/bash

cd "$(dirname "$0")" || exit 1
make || exit 1
./app
status=$?
make clean
exit "$status"
