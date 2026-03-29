#!/bin/bash
set -euxo pipefail

gcc -shared libsum.c -o libsum.so
gcc cdynamic.c -o cdynamic.bin

LD_LIBRARY_PATH=. ./cdynamic.bin
