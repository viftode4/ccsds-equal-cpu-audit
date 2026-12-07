import sys, subprocess, json
sys.path.insert(0,sys.argv[1])  # dir with evaluate.py from the bposd-run package
import evaluate
cnt=[0]
class Stop(Exception): pass
def fake(args,input,**k):
    open(f'/tmp/bch/s{cnt[0]//2}_{[1.0,2.0][cnt[0]%2]}.txt','w').write(input); cnt[0]+=1
    class R: stdout='arm,valid\n'
    # fake result with right length so run() continues? simpler: return None-ish and catch
    raise Stop
evaluate.subprocess.run=fake
code=evaluate.systematic_code(__import__('pathlib').Path(sys.argv[2]))
seeds=json.load(open(sys.argv[3]))
for si,seed in enumerate(seeds):
    for i,snr in enumerate([1.0,2.0]):
        try: evaluate.run('x',code,(seed<<8)|i,snr,256,500000,False)
        except Stop: pass
