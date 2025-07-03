#!/bin/bash
wmake clean
wmake

if ls *.err >/dev/null 2>&1; then
    echo "************************ !!!!! ERRORS/WARNINGS: !!!!!"
    ls *.err
else
    echo "************************ NO ERRORS/WARNINGS"
fi