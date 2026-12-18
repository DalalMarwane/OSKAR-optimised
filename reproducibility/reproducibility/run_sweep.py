#!/usr/bin/env python3
"""Reconstructed stream, source-chunk and I/O sweep; retain logs and median timings."""
import argparse
import csv
from collections import defaultdict
import math
import os
from pathlib import Path
import re
import statistics
import subprocess
import sys

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("mode", choices=["streams", "chunks", "io"])
    p.add_argument("--runner", type=Path, required=True,
                   help="Executable invoked as runner VERSION driver.py nt nf bt bf chunk")
    p.add_argument("--driver", type=Path, default=Path(__file__).with_name("simulate.py"))
    p.add_argument("--output", type=Path, required=True)
    p.add_argument("--sizes", nargs="+", type=int, default=[8,16,32,64])
    p.add_argument("--chunk", type=int, default=100000)
    p.add_argument("--reps", type=int, default=5)
    p.add_argument("--streams", nargs="+", type=int, default=[2,4,8])
    p.add_argument("--channel-var", help="Exact channel-count environment variable in the tested build")
    p.add_argument("--station-var", help="Exact station-lane environment variable in the tested build")
    p.add_argument("--station-lanes", type=int, default=4)
    p.add_argument("--version", choices=["original","optimised"], default="optimised",
                   help="Version to use for the fixed-workload chunk/I/O sweep")
    args = p.parse_args()
    if min(args.reps, args.chunk, args.station_lanes, *args.sizes, *args.streams) <= 0:
        p.error("Positive configuration values required")
    if args.mode == "streams" and not (args.channel_var and args.station_var):
        p.error("Specify confirmed --channel-var and --station-var from your tested source")
    for name in (args.channel_var, args.station_var):
        if name and not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*",name):
            p.error(f"Invalid environment variable: {name}")
    root = args.output.resolve()
    root.mkdir(parents=True, exist_ok=False)
    chunks = [round(10**(3+3*i/19)) for i in range(20)] if args.mode=="chunks" else [args.chunk]
    # The actual total source count is controlled by SKY_MODEL, never by chunk.
    base = [(n,c,f) for n in args.sizes for c in chunks
            for f in (["ms","zarr"] if args.mode=="io" else [os.environ.get("OUTPUT_FORMAT","ms")])]
    rows=[]
    for n,chunk,fmt in base:
        configs = [("original",0)] + [("optimised",k) for k in args.streams] if args.mode=="streams" else [(args.version,None)]
        for rep in range(1,args.reps+1):
            order = configs if rep%2 else list(reversed(configs))
            for version,streams in order:
                run=root/f"{version}_n{n}_c{chunk}_{fmt}_s{streams}_r{rep}"
                run.mkdir()
                env=os.environ.copy()
                env.update(OUTPUT_FORMAT=fmt, OSKAR_RUN_DIR=str(run))
                env.pop("OSKAR_MPI_TRANSFER", None)
                if streams is not None:
                    for key,val in [(args.channel_var,streams),(args.station_var,args.station_lanes)]:
                        if version=="original": env.pop(key,None)
                        else: env[key]=str(val)
                command=[str(args.runner.resolve()),version,str(args.driver.resolve()),*[str(n)]*4,str(chunk)]
                with (run/"simulation.log").open("w") as log:
                    subprocess.run(command,env=env,cwd=run,stdout=log,stderr=subprocess.STDOUT,check=True)
                logtext=(run/"simulation.log").read_text()
                matches=re.findall(r"REPRO_SIM_SECONDS=([0-9.eE+-]+)",logtext)
                if not matches:
                    matches=re.findall(r"Total execution time is\s*:\s*([0-9.eE+-]+)",logtext)
                if not matches: raise RuntimeError(f"Missing simulation time in {run}")
                elapsed=float(matches[-1])
                if not math.isfinite(elapsed) or elapsed<=0: raise RuntimeError(f"Invalid timing in {run}")
                rows.append(dict(version=version,time_steps=n,channels=n,chunk=chunk,output_format=fmt,
                                 channel_streams=streams,station_lanes=(args.station_lanes if streams else 0)
                                 if streams is not None else None,repetition=rep,execution_time_s=elapsed))
                with (root/"runs.csv").open("w",newline="") as f:
                    w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    groups=defaultdict(list)
    for row in rows:
        key=tuple(row[k] for k in ("version","time_steps","channels","chunk","output_format","channel_streams","station_lanes"))
        groups[key].append(row["execution_time_s"])
    with (root/"summary.csv").open("w",newline="") as f:
        w=csv.writer(f); w.writerow(["version","time_steps","channels","chunk","output_format","channel_streams","station_lanes","reps","median_s","speedup_vs_original"])
        for key,times in groups.items():
            median=statistics.median(times)
            reference=("original",*key[1:5],0,0)
            speed=statistics.median(groups[reference])/median if reference in groups else ""
            w.writerow([*key,len(times),median,speed])

if __name__=="__main__":
    main()
