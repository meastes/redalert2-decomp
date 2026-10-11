#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
if [[ $# -eq 0 && -z "${RA2_DATA_DIR:-}" && -f private/game/ra2.mix ]]; then
  exec build/native/redalert2-native --data-dir "$PWD/private/game"
fi
exec build/native/redalert2-native "$@"
