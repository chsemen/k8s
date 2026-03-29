#!/bin/bash

set -euxo pipefail

gcc work.c -static -o work.bin
