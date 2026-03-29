#!/bin/bash
set -euxo pipefail

gcc chroot.c -o chroot.bin
gcc chroot.c -o chroot-static.bin -static
