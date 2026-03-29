#!/bin/bash
set -euxo pipefail

as memory.S -g -o memory.o && ld memory.o -o memory.bin
