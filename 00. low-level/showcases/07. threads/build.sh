#!/bin/bash
set -euxo pipefail

gcc cthreads.c -o cthreads.bin -lpthread
