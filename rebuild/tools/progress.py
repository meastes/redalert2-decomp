"""progress.py: append one line to rebuild/manifest/progress.csv from the rebuild catalog (rows the
whole-file build accepts) and provenance.csv (class a/b/c). Bytes are main's frozen extents (body
and padding). Lane-hours count from the trial's start, 2026-11-17 18:17Z (lane R)."""
import csv, json, time, datetime
import rebuild as R, catalog_io
START = datetime.datetime(2026, 11, 17, 18, 17, tzinfo=datetime.timezone.utc)
TEXT = 3769805                       # .text bytes (docs/STATUS.md denominator)
LIBRARY, ASSEMBLY = 89127, 16999     # linked library and assembled bytes the build reproduces (receipt)
cat = catalog_io.load(R.MANIFEST / 'catalog')
prov = {r['entry']: r['class'] for r in csv.DictReader(open(R.MANIFEST / 'provenance.csv'))}
split = {k: [0, 0] for k in 'abc'}
workers_path = R.MANIFEST / 'workers.csv'
worker_units = {r['unit']: r['worker'] for r in csv.DictReader(open(workers_path))} if workers_path.exists() else {}
workers = [0, 0]
for row in cat['regions']:
    if row['source'].split('/')[-1].rsplit('.', 1)[0] in worker_units:
        workers[0] += 1; workers[1] += row['full_extent_bytes']; continue      # reported apart
    cls = prov.get('%08x' % row['entry'], 'a')
    split[cls][0] += 1; split[cls][1] += row['full_extent_bytes']
units = len({r['source'] for r in cat['regions']})
now = datetime.datetime.now(datetime.timezone.utc)
total_b = sum(v[1] for v in split.values())    # this lane's rows; worker rows are in workers_*
line = dict(time_utc=now.strftime('%Y-%m-%dT%H:%MZ'), units=units, functions_exact=len(cat['regions']),
            bytes_exact=total_b, a_functions=split['a'][0], a_bytes=split['a'][1], b_functions=split['b'][0],
            b_bytes=split['b'][1], c_functions=split['c'][0], c_bytes=split['c'][1],
            workers_functions=workers[0], workers_bytes=workers[1],
            lane_hours='%.2f' % ((now - START).total_seconds() / 3600),
            source_share_of_text='%.3f%%' % (100.0 * (total_b + workers[1]) / TEXT),
            reproduced_text='%.3f%%' % (100.0 * (total_b + workers[1] + LIBRARY + ASSEMBLY) / TEXT))
path = R.MANIFEST / 'progress.csv'
new = not path.exists()
with open(path, 'a', newline='') as f:
    w = csv.DictWriter(f, fieldnames=list(line)); new and w.writeheader(); w.writerow(line)
print(line)
