#!/usr/bin/env python3
# Copyright (C) 2026 Matthias Niethammer
"""Summarise cyclicRemap runs as markdown tables, next to reference values.

    summary.py [--sheets] [--reference DIR] CASE_DIR...

Reads <CASE_DIR>/postProcessing/cyclicRemap/<run>/{table.dat,timing.dat} and
prints, per case, the error after one map, one round trip and 250 round trips,
the conservation drift, the overshoot and the cost of every run, with the
values measured by ESI OpenFOAM v2206 (reference/esi-v2206*.csv) as extra rows.
--sheets adds one complete sheet per order and profile.

Definitions (e = a field minus the exact cell averages on the same mesh):
  L1 = sum V|e| / sum V,  Linf = max|e|            (printed as ≈0 when at most
  the round-off floor 2 k 1e-12 max|u0|, k = 1 or the last cycle)
  gain       L1 error of intersection / L1 error of the method, last cycle
  growth     L1 error after the last cycle / after the first
  drift      max over A and B at the last cycle of |sum V u - sum V u0| / sum V|u0|
  overshoot  max over both meshes and all cycles of the excursion beyond the
             profile's range, in % of the range
"""
import argparse, csv, glob, os, sys

CASES = ['nestedPair', 'nonNestedPair', 'polygonalPair', 'controlPair']
RANGE = {'linear': (-1.5, 3.5), 'narrowHill': (0, 1), 'wideHill': (1, 3), 'disc': (0, 1)}
PROFS = list(RANGE)
TITLE = {'linear': 'linear', 'narrowHill': 'narrow hill', 'wideHill': 'wide hill', 'disc': 'disc'}
LABEL = {'intersection': 'dev intersection', 'nearest': 'dev nearest',
         'corrected-zeroGradient': 'ESI corrected, zeroGradient walls',
         'corrected-calculated': 'ESI corrected, calculated walls',
         'limited-zeroGradient': 'ESI limited, zeroGradient walls',
         'limited-calculated': 'ESI limited, calculated walls'}
COLS = ['oneMapL1', 'oneMapLinf', 'oneTripL1', 'oneTripLinf', 'trips250L1',
        'trips250Linf', 'gainL1', 'gainLinf', 'growth', 'drift', 'overshoot']


def read_table(path):
    meta, names, data = {}, None, []
    for line in open(path):
        if line.startswith('#'):
            w = line[1:].split(None, 1)
            if len(w) == 2:
                meta[w[0]] = w[1].strip()
        elif line.startswith('half cycle mesh'):
            names = line.split()[3:]
        elif line.strip():
            f = line.split()
            data.append([int(f[0]), int(f[1]), f[2]] + [float(x) for x in f[3:]])
    col = {n: [r[3 + i] for r in data] for i, n in enumerate(names)}
    return meta, col


def sci(x):
    """1.25e-2, not 1.25e-02; no exponent for 1.00"""
    m, e = ('%.2e' % x).split('e')
    return m if int(e) == 0 else '%se%d' % (m, int(e))


def sig(x, floor):
    return '≈0' if x <= floor else sci(x)


def ratio(num, den, fl_num, fl_den):
    return '–' if num <= fl_num or den <= fl_den else '%.3g' % (num / den)


def measure(meta, col, p):
    """The error, drift and overshoot numbers of one profile of one run."""
    n = int(meta['nCycles'])
    u0 = max(abs(col[p + '.min'][0]), abs(col[p + '.max'][0]))
    fl1, fln = 2e-12 * u0, 2 * n * 1e-12 * u0
    e = lambda h, c: col['%s.%s' % (p, c)][h]
    m = {'fl1': fl1, 'fln': fln, 'oneMapL1': e(1, 'L1err'), 'oneMapLinf': e(1, 'LinfErr'),
         'oneTripL1': e(2, 'L1err'), 'oneTripLinf': e(2, 'LinfErr'),
         'trips250L1': e(2 * n, 'L1err'), 'trips250Linf': e(2 * n, 'LinfErr')}
    m['drift'] = max(abs(e(h, 'integralDrift')) for h in (2 * n - 1, 2 * n)) / col[p + '.absIntegral'][0]
    lo, hi = RANGE.get(p, (None, None))
    if lo is not None:
        ex = max(max(col[p + '.max'][h] - hi, lo - col[p + '.min'][h], 0) for h in range(1, 2 * n + 1))
        m['overshoot'] = 0 if ex <= fln else 100 * ex / (hi - lo)
    return m


def fmt(m, ref):
    """The eleven printed columns of one method; ref is the intersection's measure."""
    out = {'oneMapL1': sig(m['oneMapL1'], m['fl1']), 'oneMapLinf': sig(m['oneMapLinf'], m['fl1']),
           'oneTripL1': sig(m['oneTripL1'], m['fl1']), 'oneTripLinf': sig(m['oneTripLinf'], m['fl1']),
           'trips250L1': sig(m['trips250L1'], m['fln']), 'trips250Linf': sig(m['trips250Linf'], m['fln']),
           'drift': '0' if m['drift'] == 0 else sci(m['drift']),
           'overshoot': '0' if m['overshoot'] == 0 else '%.2g' % m['overshoot']}
    for c, k in (('gainL1', 'trips250L1'), ('gainLinf', 'trips250Linf')):
        out[c] = ratio(ref[k], m[k], ref['fln'], m['fln'])
    out['growth'] = ratio(m['trips250L1'], m['oneTripL1'], m['fln'], m['fl1'])
    return out


def collect(case_dirs, refdir):
    rows, timing, constant = {}, {}, {}
    for cd in case_dirs:
        case = os.path.basename(os.path.abspath(cd))
        runs = {}
        for t in sorted(glob.glob(os.path.join(cd, 'postProcessing/cyclicRemap/*/table.dat'))):
            meta, col = read_table(t)
            runs[(meta['meshA'], meta['meshB'], meta['engine'])] = (meta, col, os.path.dirname(t))
        for (a, b, eng), (meta, col, d) in runs.items():
            if eng == 'intersection':
                constant[(case, a, b)] = max(max(col['constant.L1err']), max(col['constant.LinfErr']))
        for (a, b, eng), (meta, col, d) in runs.items():
            for p in PROFS:
                rows.setdefault((case, a, b, p), {})[eng] = fmt(measure(meta, col, p), ref_of(runs, a, b, p))
            tm = {l.split()[0]: float(l.split()[1]) for l in open(os.path.join(d, 'timing.dat'))
                  if l.strip() and not l.startswith('#')}
            timing[(case, a, b, eng)] = tm
    for r in csv.DictReader(open(os.path.join(refdir, 'esi-v2206.csv'), encoding='utf-8')):
        k = (r['case'], r['meshA'], r['meshB'], r['profile'])
        if k in rows:
            rows[k][r['method']] = {c: r[c] for c in COLS}
    esi = {}
    for r in csv.DictReader(open(os.path.join(refdir, 'esi-v2206-timing.csv'), encoding='utf-8')):
        if r['walls'] == 'zeroGradient':
            esi[(r['case'], r['meshA'], r['meshB'], r['method'])] = float(r['wallSecondsPerCall'])
    return rows, timing, constant, esi


def ref_of(runs, a, b, p):
    meta, col, _ = runs[(a, b, 'intersection')]
    return measure(meta, col, p)


def num(s):
    return 0.0 if s in ('≈0', '–') else float(s)


def table(header, body):
    return '\n'.join(['| ' + ' | '.join(header) + ' |', '|' + '---|' * len(header)] +
                     ['| ' + ' | '.join(r) + ' |' for r in body]) + '\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cases', nargs='+')
    ap.add_argument('--sheets', action='store_true', help='print every order and profile in full')
    ap.add_argument('--overview', action='store_true', help='print the median gains over first order, per case')
    ap.add_argument('--reference', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '../reference'))
    args = ap.parse_args()
    rows, timing, constant, esi = collect(args.cases, args.reference)
    methods = list(LABEL)
    for case in [c for c in CASES if any(k[0] == c for k in rows)]:
        orders = sorted({(k[1], k[2]) for k in rows if k[0] == case}, key=lambda o: (o[0] != 'hex60', o))
        print('## %s\n' % case)
        for title, c in (('One map, L1 error on B', 'oneMapL1'), ('250 round trips, L1 error on A', 'trips250L1'),
                         ('250 round trips, Linf error on A', 'trips250Linf'), ('Gain of 250-round-trip L1 error over first order', 'gainL1')):
            hdr = ['method'] + ['%s, %s→%s' % (TITLE[p], a, b) for p in PROFS for (a, b) in orders]
            body = [[LABEL[m]] + [rows[(case, a, b, p)].get(m, {}).get(c, '') for p in PROFS for (a, b) in orders]
                    for m in methods if any(m in rows[k] for k in rows if k[0] == case)]
            print('**%s**\n\n%s' % (title, table(hdr, body)))
        body = []
        for m in methods:
            ks = sorted((k for k in rows if k[0] == case and m in rows[k]), key=lambda k: (orders.index((k[1], k[2])), k[3]))
            if not ks:
                continue
            dsc = [rows[k][m]['overshoot'] for k in ks if k[3] == 'disc']
            sm = [(num(rows[k][m]['overshoot']), k) for k in ks if k[3] != 'disc']
            dr = max((num(rows[k][m]['drift']), k) for k in ks)
            body.append([LABEL[m], ' / '.join('%s (%s→%s)' % (rows[k][m]['overshoot'], k[1], k[2]) for k in ks if k[3] == 'disc'),
                         '%.2g (%s, %s→%s)' % (max(sm)[0], TITLE[max(sm)[1][3]], max(sm)[1][1], max(sm)[1][2]),
                         '%s (%s, %s→%s)' % (sci(dr[0]), TITLE[dr[1][3]], dr[1][1], dr[1][2])])
        print('**Costs: overshoot (%% of range) and worst relative drift of the integral**\n\n%s' %
              table(['method', 'overshoot, disc', 'overshoot, smooth profiles, worst', 'conservation drift, worst'], body))
        print('**Constant profile** (must stay exactly 2): largest error over all cycles, intersection: %s\n' %
              ', '.join('%s→%s %s' % (a, b, sci(constant[(case, a, b)])) for (a, b) in orders if (case, a, b) in constant))
        body = []
        for (a, b) in orders:
            tm = timing.get((case, a, b, 'intersection'))
            if tm:
                body.append(['%s→%s' % (a, b), '%.2f' % tm['mapperConstructionAB'], '%.2f' % tm['mapperConstructionBA'],
                             '%.3f' % (1e3 * tm['secondsPerMap'])] +
                            ['%.2f' % esi[(case, a, b, m)] if (case, a, b, m) in esi else '' for m in ('cellVolumeWeight', 'corrected', 'limited')])
        print('**Cost, wall-clock seconds** (dev: serial, one process, mapper construction once per direction and a map '
              'of all 5 profiles; ESI: one `mapFieldsPar` call per map, which also reads and writes, from the reference file)\n\n%s' %
              table(['order', 'dev: build A→B mapper (s)', 'dev: build B→A mapper (s)', 'dev: one map (ms)',
                     'ESI cellVolumeWeight per call (s)', 'ESI corrected per call (s)', 'ESI limited per call (s)'], body))
        if args.overview:
            def med(m, c):
                v = sorted(float(rows[k][m][c]) for k in rows if k[0] == case and m in rows[k]
                           and rows[k][m][c] not in ('–', '≈0') and rows[k]['intersection'][c] not in ('–', '≈0'))
                return ('%.3g' % (v[len(v) // 2] if len(v) % 2 else (v[len(v) // 2 - 1] + v[len(v) // 2]) / 2)) if v else '–'
            print('**Median gain over first order after 250 round trips, L1 / Linf** (sheets where both errors are above round-off)\n\n%s' %
                  table(['method', 'median gain L1', 'median gain Linf'],
                        [[LABEL[m], med(m, 'gainL1'), med(m, 'gainLinf')] for m in methods[1:] if any(m in rows[k] for k in rows if k[0] == case)]))
        if args.sheets:
            for (a, b) in orders:
                for p in PROFS:
                    print('#### %s→%s, %s\n\n%s' % (a, b, TITLE[p], table(
                        ['method', 'one map L1', 'one map Linf', 'one round trip L1', 'one round trip Linf',
                         '250 trips L1', '250 trips Linf', 'gain L1', 'gain Linf', 'growth', 'conservation drift', 'overshoot %'],
                        [[LABEL[m]] + [rows[(case, a, b, p)][m][c] for c in COLS] for m in methods if m in rows[(case, a, b, p)]])))


if __name__ == '__main__':
    sys.exit(main())
