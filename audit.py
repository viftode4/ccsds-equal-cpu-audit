#!/usr/bin/env python3
"""Score any decoder on the frozen frames at measured CPU.
usage: audit.py 'DECODER CMD' input.txt [input.txt ...]
The command reads one input file on stdin (format: README.md) and prints one line per frame:
the decoded codeword as hex (same hex convention as the input's sent codeword).
Prints frame errors, frames, and user+sys CPU microseconds per frame (child process)."""
import sys, subprocess, resource
cmd = sys.argv[1]; tot_fe = tot_f = 0; tot_cpu = 0.0
for path in sys.argv[2:]:
    sent = [l.split()[0] for l in open(path).read().split('\n')[2:] if l.strip()]
    r0 = resource.getrusage(resource.RUSAGE_CHILDREN)
    out = subprocess.run(cmd, shell=True, stdin=open(path), capture_output=True, text=True).stdout.split()
    r1 = resource.getrusage(resource.RUSAGE_CHILDREN)
    cpu = (r1.ru_utime + r1.ru_stime) - (r0.ru_utime + r0.ru_stime)
    fe = sum(1 for i, s in enumerate(sent) if i >= len(out) or int(out[i], 16) != int(s, 16))
    print(f"{path}: {fe}/{len(sent)} frame errors, {1e6*cpu/len(sent):.0f} us/frame")
    tot_fe += fe; tot_f += len(sent); tot_cpu += cpu
print(f"TOTAL {tot_fe}/{tot_f} frame errors, {1e6*tot_cpu/tot_f:.0f} us/frame")
