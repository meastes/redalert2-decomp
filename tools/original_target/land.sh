#!/bin/zsh
# land.sh UNIT...: the adoption pipeline for units whose text is staged in build/r/stage7 (or already in
# src): conform externs, init, learn, header-static prologue, vtable slots (per-unit inline
# copies), guard what is not exact, re-learn; one summary line per unit, then one catalog (lane R2).
cd "${0:A:h}/../.." || exit 1
P=${RA2_PYTHON:-python3}
LOCK=build/r/batch.lock
mkdir $LOCK 2>/dev/null || { echo "batch lock held ($(cat $LOCK/owner 2>/dev/null)); not starting"; exit 1; }
echo "pid $$ land $(date -u +%H:%MZ)" > $LOCK/owner
trap 'rm -rf $LOCK' EXIT INT TERM
# Step output goes to one log per run (lane O277): build/r/land.log, or RA2_LOG.
LOG=${RA2_LOG:-$PWD/build/r/land.log}; print "land.sh $* ($(date -u +%H:%M:%SZ))" >| $LOG
for u in "$@"; do
  print "== $u" >>$LOG
  [[ -f src/$u.cpp ]] || /bin/cp -f build/r/stage7/$u.cpp src/$u.cpp
  /bin/rm -rf build/r/inc.snap; /bin/cp -R include build/r/inc.snap
  (cd tools/original_target && $P -B move_externs.py $u >>$LOG 2>&1)
  $P -B tools/original_target/rebuild.py init $u --auto >>$LOG 2>&1 || { echo "$u: init failed"; continue; }
  $P - $u <<'PY'
import json, sys
u = json.load(open('manifests/units.json'))
info = u[sys.argv[1]]
gr = any('/GR' in o for o in info['main_options'])
info['options'] = ['/O2', '/Ob2', '/G5', '/Gy', '/Gr'] + (['/GR'] if gr else [])
open('manifests/units.json', 'w').write(json.dumps(u, indent=1) + '\n')
PY
  first=$($P -B tools/original_target/rebuild.py check $u --learn 2>&1 | grep -o "[0-9]*/[0-9]* rows exact\|error C[0-9]*" | head -1)
  if [[ $first == error* ]]; then
    # Park the unit: the headers go back to what they were, the text back to the stage.
    err=$($P -B tools/original_target/rebuild.py check $u 2>&1 | grep -m1 "error C" | sed 's/.*\\src\\//' | cut -c1-120)
    /bin/rm -rf include; /bin/cp -R build/r/inc.snap include
    /bin/rm -f src/$u.cpp
    $P - $u <<'PY'
import json, sys
p = 'manifests/units.json'; u = json.load(open(p)); u.pop(sys.argv[1], None)
open(p, 'w').write(json.dumps(u, indent=1) + '\n')
PY
    echo "$u: parked, compile error: $err"; continue
  fi
  (cd tools/original_target && $P xcu.py $u >>$LOG 2>&1; $P databind.py $u >>$LOG 2>&1)
  missing=$($P -B tools/original_target/rebuild.py check $u --learn 2>>$LOG | grep -c "missing  _\$E\|differs  _\$E")
  if (( missing > 0 )); then tools/original_target/prologue.sh $u >>$LOG 2>&1; fi
  for i in 1 2; do (cd tools/original_target && $P vtables.py $u --learn >>$LOG 2>&1); $P -B tools/original_target/rebuild.py check $u --learn >>$LOG 2>&1; done
  (cd tools/original_target && $P xcu.py $u >>$LOG 2>&1)
  before=$($P -B tools/original_target/rebuild.py check $u --learn 2>&1 | grep -o "[0-9]*/[0-9]* rows exact" | head -1)
  /bin/cp -f build/r/last/$u.json build/r/last/$u.preguard.json; /bin/cp -f src/$u.cpp build/r/$u.preguard.cpp
  g=$(cd tools/original_target && $P -B guard.py $u 2>&1 | head -1)
  for i in 1 2 3; do
    $P -B tools/original_target/rebuild.py check $u --learn >>$LOG 2>&1; (cd tools/original_target && $P xcu.py $u >>$LOG 2>&1)
    $P -B tools/original_target/rebuild.py check $u --learn >>$LOG 2>&1
    r=$(cd tools/original_target && $P -B guard.py $u --refine ../../build/r/last/$u.preguard.json 2>&1 | tail -1)
    [[ $r == *" 0 drafts unguarded"* ]] && break
  done
  g="$g; $r"
  $P -B tools/original_target/rebuild.py check $u --learn >>$LOG 2>&1; (cd tools/original_target && $P xcu.py $u >>$LOG 2>&1)
  after=$($P -B tools/original_target/rebuild.py check $u --learn 2>&1 | grep -o "[0-9]*/[0-9]* rows exact\|error C[0-9]*: .*" | head -1)
  # Guards that break the compile or cost exact rows are taken back: the drafts stay unguarded.
  if [[ $after == error* || ${after%%/*} -lt ${before%%/*} ]]; then
    /bin/cp -f build/r/$u.preguard.cpp src/$u.cpp
    $P -B tools/original_target/rebuild.py check $u --learn >>$LOG 2>&1; (cd tools/original_target && $P xcu.py $u >>$LOG 2>&1)
    after="$($P -B tools/original_target/rebuild.py check $u --learn 2>&1 | grep -o "[0-9]*/[0-9]* rows exact" | head -1) (guards taken back)"
  fi
  echo "$u: first $first; settled $before; $g; final $after"
done
$P -B tools/original_target/rebuild.py catalog 2>&1 | head -1
echo "step output: ${LOG#$PWD/}"
