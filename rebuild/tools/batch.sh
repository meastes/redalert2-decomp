#!/bin/zsh
# batch.sh UNIT...: adopt, initialise, settle and bind each unit; one summary line per unit (lane R).
cd "${0:A:h}/../.." || exit 1
P=${RA2_PYTHON:-python3}
for u in "$@"; do
  $P -B rebuild/tools/rebuild.py adopt $u >/dev/null 2>&1
  $P -B rebuild/tools/rebuild.py init $u --auto >/dev/null 2>&1 || { echo "$u: init failed"; continue; }
  $P - $u <<'PY'
import json, sys
u = json.load(open('rebuild/manifest/units.json'))
info = u[sys.argv[1]]
gr = any('/GR' in o for o in info['main_options'])
info['options'] = ['/O2', '/Ob2', '/G5', '/Gy', '/Gr'] + (['/GR'] if gr else [])
open('rebuild/manifest/units.json', 'w').write(json.dumps(u, indent=1) + '\n')
PY
  for i in 1 2; do
    $P -B rebuild/tools/rebuild.py check $u --learn >/dev/null 2>&1
    (cd rebuild/tools && $P xcu.py $u >/dev/null 2>&1; $P databind.py $u >/dev/null 2>&1)
    $P -B rebuild/tools/rebuild.py catalog >/dev/null 2>&1
    (cd rebuild/tools && $P vtables.py $u --learn >/dev/null 2>&1)
  done
  r=$($P -B rebuild/tools/rebuild.py check $u 2>&1 | grep "rows exact\|error" | head -2 | tr '\n' ' ')
  echo "$u: $r"
done
