#!/usr/bin/env python3
"""Portable adaptation of the recovered five-argument OSKAR simulation driver."""
import argparse
import os
from pathlib import Path
import time

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("n_time", "n_freq", "time_block", "freq_block", "chunk"):
        parser.add_argument(name, type=int)
    args = parser.parse_args()
    if min(vars(args).values()) <= 0:
        parser.error("All five values must be positive.")
    import oskar
    sky = Path(os.environ["SKY_MODEL"]).resolve(strict=True)
    tel = Path(os.environ["TELESCOPE_MODEL"]).resolve(strict=True)
    out = Path(os.environ.get("OSKAR_RUN_DIR", ".")).resolve()
    out.mkdir(parents=True, exist_ok=True)
    fmt = os.environ.get("OUTPUT_FORMAT", "ms")
    if fmt not in ("ms", "zarr"):
        raise ValueError("OUTPUT_FORMAT must be ms or zarr")
    output = out / ("vis." + fmt)
    if output.exists():
        raise FileExistsError(output)
    params = {
        "simulator": {"use_gpus": True, "double_precision": False,
                      "max_sources_per_chunk": args.chunk},
        "sky": {"oskar_sky_model/file": str(sky)},
        "observation": {
            "num_channels": args.n_freq, "start_frequency_hz": 50e6,
            "frequency_inc_hz": (350e6-50e6)/100,
            "phase_centre_ra_deg": 20, "phase_centre_dec_deg": -30,
            "num_time_steps": args.n_time,
            "start_time_utc": "01-01-2000 14:00:00.000",
            "length": "12:00:00.000",
        },
        "telescope": {"input_directory": str(tel)},
        "interferometer": {
            "max_time_samples_per_block": args.time_block,
            "max_channels_per_block": args.freq_block,
            ("ms_filename" if fmt == "ms" else "zarr_filename"): str(output),
            "channel_bandwidth_hz": 1e6, "time_average_sec": 10,
        },
    }
    print("OSKAR module:", oskar.__file__, flush=True)
    settings = oskar.SettingsTree("oskar_sim_interferometer")
    settings.from_dict(params)
    sim = oskar.Interferometer(settings=settings)
    start = time.perf_counter()
    sim.run()
    elapsed = time.perf_counter()-start
    print(f"REPRO_SIM_SECONDS={elapsed:.9f}", flush=True)
    if not output.exists():
        raise RuntimeError(f"Expected output not created: {output}")

if __name__ == "__main__":
    main()
