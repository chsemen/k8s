#!/bin/bash
set -euxo pipefail

gcc cpu.c -o cpu.bin -static
gcc memory.c -o memory.bin -static
