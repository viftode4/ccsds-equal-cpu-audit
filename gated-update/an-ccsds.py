import csv, sys, collections
def load(p):
    d = collections.defaultdict(dict)
    for r in csv.DictReader(open(p)):
        assert r['valid']=='1'
        d[r['arm']][(r['seed_idx'],r['snr_idx'],r['frame'])] = (int(r['fe']), int(r['cpu_ns']))
    return d
def stats(d, a):
    v = d[a].values(); return sum(x[0] for x in v), sum(x[1] for x in v)
if __name__ == '__main__':
    base = [load(p) for p in sys.argv[1].split(',')]
    li = [load(p) for p in sys.argv[2].split(',')]
    n = len(base[0]['gate24'])
    print('frames', n)
    for i, b in enumerate(base):
        print(f'base{i}', {a: stats(b, a) for a in ('projected','gate16','gate24')})
    for i, l in enumerate(li):
        print(f'li{i}  ', {'Li(gate24 slot)': stats(l, 'gate24'), 'gate16(unchanged)': stats(l, 'gate16')})
    # paired counts vs base0 gate24, Li run0
    def paired(x, y):
        ks = x.keys()
        both = sum(1 for k in ks if x[k][0] and y[k][0])
        xo = sum(1 for k in ks if x[k][0] and not y[k][0])
        yo = sum(1 for k in ks if y[k][0] and not x[k][0])
        return both, xo, yo
    for i in range(len(base)):
      for j in range(len(li)):
        print(f'paired gate24(base{i}) vs Li(li{j}): both-fail, only-gate24-fails, only-Li-fails', paired(base[i]['gate24'], li[j]['gate24']))
    for i in range(len(base)):
        print(f'paired gate24 vs gate16 base{i}', paired(base[i]['gate24'], base[i]['gate16']))
    print('paired gate24 base0 vs base1 (run-to-run)', paired(base[0]['gate24'], base[1]['gate24']))
    print('paired Li li0 vs li1 (run-to-run)', paired(li[0]['gate24'], li[1]['gate24']))
