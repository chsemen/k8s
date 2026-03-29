#!/bin/bash
set -euxo pipefail

gcc csignal.c -o csignal.bin

# kill -s TERM <pid>
