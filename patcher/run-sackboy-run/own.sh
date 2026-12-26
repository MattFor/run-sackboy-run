#!/usr/bin/env bash
# own.sh OUT: build the files of the port that come from source. It needs no file of the game.
set -euo pipefail
exec "$(dirname "$0")/../../bin/run-sackboy-run-build" --parts "$1"
