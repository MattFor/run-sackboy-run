#!/usr/bin/env bash
# build.sh GAME_APK OUT.apk: build the port. The OBB files are beside the APK.
set -euo pipefail
exec "$(dirname "$0")/../../bin/run-sackboy-run-build" "$1" "$(dirname "$1")" "$2"
