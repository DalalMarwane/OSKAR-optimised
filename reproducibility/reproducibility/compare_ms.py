#!/usr/bin/env python3
"""Chunked Measurement Set consistency check (new, not the original validation script)."""
import argparse
import math
import numpy as np

def main():
    from casacore.tables import table
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("original")
    p.add_argument("optimised")
    p.add_argument("--rtol",type=float,required=True)
    p.add_argument("--atol",type=float,required=True)
    p.add_argument("--rows-per-block",type=int,default=1024)
    args=p.parse_args()
    if args.rows_per_block<=0 or min(args.atol,args.rtol)<0:
        p.error("Invalid block or tolerance")
    with table(args.original,readonly=True,ack=False) as a, table(args.optimised,readonly=True,ack=False) as b:
        if a.nrows()!=b.nrows() or a.nrows()==0:
            raise ValueError("Row count mismatch or empty Measurement Sets")
        sq_err=sq_ref=0.0
        count=0
        max_err=0.0
        exact=True
        within=True
        metadata=True
        for start in range(0,a.nrows(),args.rows_per_block):
            n=min(args.rows_per_block,a.nrows()-start)
            for col in ("UVW","TIME","ANTENNA1","ANTENNA2","FLAG"):
                x,y=(t.getcol(col,start,n) for t in (a,b))
                metadata &= np.array_equal(x,y)
            x,y=(t.getcol("DATA",start,n) for t in (a,b))
            if x.shape!=y.shape or not np.isfinite(x).all() or not np.isfinite(y).all():
                raise ValueError("Invalid or mismatched DATA")
            exact &= np.array_equal(x,y)
            within &= np.allclose(y,x,rtol=args.rtol,atol=args.atol)
            d=y.astype(np.complex128)-x.astype(np.complex128)
            sq_err+=float(np.sum(np.abs(d)**2))
            sq_ref+=float(np.sum(np.abs(x.astype(np.complex128))**2))
            max_err=max(max_err,float(np.max(np.abs(d))))
            count+=d.size
        print(f"DATA equal: {exact}\nWithin tolerance: {within}\nMetadata equal: {metadata}")
        print(f"Maximum absolute error: {max_err:.9e}\nRMSE: {math.sqrt(sq_err/count):.9e}")
        print(f"Relative L2 error: {math.sqrt(sq_err/sq_ref) if sq_ref else (0 if sq_err==0 else math.inf):.9e}")
        raise SystemExit(0 if within and metadata else 1)

if __name__=="__main__":
    main()
