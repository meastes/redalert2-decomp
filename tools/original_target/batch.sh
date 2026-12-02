#!/bin/zsh
# batch.sh UNIT...: adopt, initialise and bind each unit, one summary line per unit; then one catalog
# pass with vtable-slot binding for the whole batch (lane R).
cd "${0:A:h}/../.." || exit 1
P=${RA2_PYTHON:-python3}
# One writer of manifests at a time: an atomic lock directory, released on exit.
LOCK=build/r/batch.lock
mkdir -p build/r
mkdir $LOCK 2>/dev/null || { echo "batch lock held ($LOCK: $(cat $LOCK/owner 2>/dev/null)); not starting"; exit 1; }
echo "pid $$ started $(date -u +%H:%MZ)" > $LOCK/owner
trap 'rm -rf $LOCK' EXIT INT TERM
# Step output goes to one log per run (lane O277): build/r/batch.log, or RA2_LOG.
LOG=${RA2_LOG:-$PWD/build/r/batch.log}; print "batch.sh $* ($(date -u +%H:%M:%SZ))" >| $LOG
for u in "$@"; do
  print "== $u" >>$LOG
  $P -B tools/original_target/rebuild.py adopt $u >>$LOG 2>&1
  $P -B tools/original_target/rebuild.py init $u --auto >>$LOG 2>&1 || { echo "$u: init failed"; continue; }
  $P - $u <<'PY'
import json, sys
u = json.load(open('manifests/units.json'))
info = u[sys.argv[1]]
gr = any('/GR' in o for o in info['main_options'])
info['options'] = ['/O2', '/Ob2', '/G5', '/Gy', '/Gr'] + (['/GR'] if gr else [])
open('manifests/units.json', 'w').write(json.dumps(u, indent=1) + '\n')
PY
  $P -B tools/original_target/rebuild.py check $u --learn >>$LOG 2>&1
  (cd tools/original_target && $P xcu.py $u >>$LOG 2>&1; $P databind.py $u >>$LOG 2>&1)
  r=$($P -B tools/original_target/rebuild.py check $u --learn 2>&1 | grep "rows exact\|error" | head -2 | tr '\n' ' ')
  echo "$u: $r"
done
$P -B tools/original_target/rebuild.py catalog >>$LOG 2>&1
for u in "$@"; do (cd tools/original_target && $P vtables.py $u --learn >>$LOG 2>&1); done
for u in "$@"; do $P -B tools/original_target/rebuild.py check $u --learn >>$LOG 2>&1; done
$P -B tools/original_target/rebuild.py catalog 2>&1 | head -1
echo "step output: ${LOG#$PWD/}"
