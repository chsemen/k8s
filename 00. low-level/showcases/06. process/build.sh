#!/bin/bash
set -euxo pipefail

as pause.S -o pause.o && ld pause.o -o pause.bin
gcc cprocess.c -o cprocess.bin
