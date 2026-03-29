#!/bin/bash
set -euxo pipefail

gcc cpause.c -o cpause.bin
gcc cpause.c -o cpause-static.bin -static
