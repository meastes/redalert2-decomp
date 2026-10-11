#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
if [[ -z "${RA2_DATA_DIR:-}" && -f private/game/ra2.mix ]]; then
  export RA2_DATA_DIR="$PWD/private/game"
fi
exec build/native/redalert2-native "$@"
