# -*- coding: utf-8 -*-
#
# Copyright (c) 2016-2025, The OSKAR Developers.
# See the LICENSE file at the top-level directory of this distribution.
#

"""Interfaces to the OSKAR interferometer simulator."""

from __future__ import absolute_import, division, print_function
import time
import sys
import traceback

try:
    from . import _interferometer_lib
except ImportError as exc:
    ERROR_MSG = exc.msg
    _interferometer_lib = None

from threading import Thread
from oskar.barrier import Barrier
from oskar.vis_block import VisBlock
from oskar.vis_header import VisHeader


# pylint: disable=useless-object-inheritance
class Interferometer(object):

    def __init__(self, precision=None, settings=None):
        if _interferometer_lib is None:
            raise RuntimeError(
                "OSKAR library not found ({})".format(ERROR_MSG)
            )

        self._capsule = None
        self._barrier = None
        self._settings = None

        if precision is not None and settings is not None:
            raise RuntimeError("Specify either precision or all settings.")

        if precision is None:
            precision = "double"

        if settings is not None:
            sim = settings.to_interferometer()
            self._capsule = sim.capsule
            self._settings = settings

        self._precision = precision
        self._sky_model_set = False
        self._telescope_model_set = False

    # -----------------------------------------------------------------------
    # CAPSULE
    # -----------------------------------------------------------------------

    def capsule_ensure(self):
        if self._capsule is None:
            self._capsule = _interferometer_lib.create(self._precision)

    def capsule_get(self):
        return self._capsule

    def capsule_set(self, new_capsule):
        name = _interferometer_lib.capsule_name(new_capsule)

        if name == "oskar_Interferometer":
            del self._capsule
            self._capsule = new_capsule
        else:
            raise RuntimeError(
                "Capsule is not of type oskar_Interferometer."
            )

    # -----------------------------------------------------------------------
    # INITIALISATION
    # -----------------------------------------------------------------------

    def check_init(self):
        self.capsule_ensure()

        if self._settings is not None:
            if not self._sky_model_set:
                sky = self._settings.to_sky()
                self.set_sky_model(sky)

            if not self._telescope_model_set:
                telescope = self._settings.to_telescope()
                self.set_telescope_model(telescope)

        _interferometer_lib.check_init(self._capsule)

    # -----------------------------------------------------------------------
    # FINALISATION
    # -----------------------------------------------------------------------

    def finalise_block(self, block_index):
        self.capsule_ensure()

        block = VisBlock()
        block.capsule = _interferometer_lib.finalise_block(
            self._capsule, block_index
        )
        return block

    def finalise(self):
        self.capsule_ensure()
        _interferometer_lib.finalise(self._capsule)

    # -----------------------------------------------------------------------
    # GETTERS
    # -----------------------------------------------------------------------

    def get_coords_only(self):
        self.capsule_ensure()
        return _interferometer_lib.coords_only(self._capsule)

    def get_num_devices(self):
        self.capsule_ensure()
        return _interferometer_lib.num_devices(self._capsule)

    def get_num_gpus(self):
        self.capsule_ensure()
        return _interferometer_lib.num_gpus(self._capsule)

    def get_num_vis_blocks(self):
        self.capsule_ensure()
        return _interferometer_lib.num_vis_blocks(self._capsule)

    # -----------------------------------------------------------------------
    # BLOCK PROCESSING
    # -----------------------------------------------------------------------

    def process_block(self, block, block_index):
        self.capsule_ensure()
        self.write_block(block, block_index)

    def reset_cache(self):
        self.capsule_ensure()
        _interferometer_lib.reset_cache(self._capsule)

    def reset_work_unit_index(self):
        self.capsule_ensure()
        _interferometer_lib.reset_work_unit_index(self._capsule)

    def run_block(self, block_index, device_id=0):
        self.capsule_ensure()
        _interferometer_lib.run_block(
            self._capsule, block_index, device_id
        )

    # -----------------------------------------------------------------------
    # MAIN RUN
    # -----------------------------------------------------------------------

    def run(self):
        self.capsule_ensure()
        self.check_init()
        self.reset_work_unit_index()

        num_devices = self.num_devices
        num_threads = num_devices + 1

        self._barrier = Barrier(num_threads)
        threads = []

        for i in range(num_threads):
            thread = Thread(
                target=self._run_blocks,
                args=[i],
                name="OSKAR-worker-{}".format(i),
            )
            threads.append(thread)

        for t in threads:
            t.start()

        for t in threads:
            t.join()

        return self.finalise()

    # -----------------------------------------------------------------------
    # SETTERS
    # -----------------------------------------------------------------------

    def set_coords_only(self, value):
        self.capsule_ensure()
        _interferometer_lib.set_coords_only(self._capsule, value)

    def set_gpus(self, device_ids):
        self.capsule_ensure()
        _interferometer_lib.set_gpus(self._capsule, device_ids)

    def set_horizon_clip(self, value):
        self.capsule_ensure()
        _interferometer_lib.set_horizon_clip(self._capsule, value)

    def set_max_sources_per_chunk(self, value):
        self.capsule_ensure()
        _interferometer_lib.set_max_sources_per_chunk(
            self._capsule, value
        )

    def set_max_times_per_block(self, value):
        self.capsule_ensure()
        _interferometer_lib.set_max_times_per_block(self._capsule, value)

    def set_num_devices(self, value):
        self.capsule_ensure()
        _interferometer_lib.set_num_devices(self._capsule, value)

    def set_observation_frequency(
        self, start_frequency_hz, inc_hz=0.0, num_channels=1
    ):
        self.capsule_ensure()
        _interferometer_lib.set_observation_frequency(
            self._capsule,
            start_frequency_hz,
            inc_hz,
            num_channels,
        )

    def set_observation_time(
        self, start_time_mjd_utc, length_sec, num_time_steps
    ):
        self.capsule_ensure()
        _interferometer_lib.set_observation_time(
            self._capsule,
            start_time_mjd_utc,
            length_sec,
            num_time_steps,
        )

    def set_output_measurement_set(self, filename):
        self.capsule_ensure()
        _interferometer_lib.set_output_measurement_set(
            self._capsule, filename
        )

    def set_output_vis_file(self, filename):
        self.capsule_ensure()
        _interferometer_lib.set_output_vis_file(self._capsule, filename)

    def set_settings_path(self, filename):
        self.capsule_ensure()
        _interferometer_lib.set_settings_path(self._capsule, filename)

    def set_sky_model(self, sky_model):
        self.capsule_ensure()
        sky_capsule = sky_model.capsule
        self._sky_model_set = True
        _interferometer_lib.set_sky_model(self._capsule, sky_capsule)

    def set_telescope_model(self, telescope_model):
        self.capsule_ensure()
        telescope_capsule = telescope_model.capsule
        self._telescope_model_set = True
        _interferometer_lib.set_telescope_model(
            self._capsule, telescope_capsule
        )

    # -----------------------------------------------------------------------
    # VISIBILITY HEADER AND OUTPUT
    # -----------------------------------------------------------------------

    def vis_header(self):
        self.capsule_ensure()
        header = VisHeader()
        header.capsule = _interferometer_lib.vis_header(self._capsule)
        return header

    def write_block(self, block, block_index):
        self.capsule_ensure()
        block_capsule = block.capsule
        _interferometer_lib.write_block(
            self._capsule, block_capsule, block_index
        )

    # -----------------------------------------------------------------------
    # PROPERTIES
    # -----------------------------------------------------------------------

    capsule = property(capsule_get, capsule_set)
    coords_only = property(get_coords_only, set_coords_only)
    num_devices = property(get_num_devices, set_num_devices)
    num_gpus = property(get_num_gpus)
    num_vis_blocks = property(get_num_vis_blocks)

    # -----------------------------------------------------------------------
    # WORKER THREAD
    # -----------------------------------------------------------------------

    def _run_blocks(self, thread_id):
        
         try:
         
          num_blocks = self.num_vis_blocks

          for b in range(num_blocks + 1):

           # Threads 1..N perform simulation.
           if thread_id > 0 and b < num_blocks:

              device_id = thread_id - 1

              start = time.perf_counter()

              self.run_block(b, device_id)

              elapsed = time.perf_counter() - start

              print(
                f"Run block {b}: {elapsed:.6f} seconds",
                flush=True
              )

           # Thread 0 finalises and processes the previous block.
           if thread_id == 0 and b > 0:

             start = time.perf_counter()

             block = self.finalise_block(b - 1)

             elapsed = time.perf_counter() - start

             print(
                f"Finalise block {b - 1}: {elapsed:.6f} seconds",
                flush=True
             )

             start = time.perf_counter()

             self.process_block(block, b - 1)

             elapsed = time.perf_counter() - start

             print(
                f"Process block {b - 1}: {elapsed:.6f} seconds",
                flush=True
             )

           # First barrier.
           self._barrier.wait()

           # Thread 0 resets the work unit index.
           if thread_id == 0:
              self.reset_work_unit_index()

           # Second barrier.
           self._barrier.wait()

         except BaseException:
           traceback.print_exc(file=sys.stderr)
           sys.stderr.flush()
           raise
