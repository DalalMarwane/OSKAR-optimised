import numpy
import oskar
import sys

size_time = sys.argv[1]
size_chan = sys.argv[2]

sky_path = "/lustre/work/pdl17432/udl66be3c/tree_simulations/parameters/sky_9896.osm"

params = {
    "simulator": {
        "use_gpus": True,
        "write_status_to_log_file" : False,
        "double_precision" : False,
        "max_sources_per_chunk" : 250000
    },
    "sky": {
        "oskar_sky_model/file": sky_path
    },
    "observation" : {
        "num_channels": size_chan,
        "start_frequency_hz": 50e6,
        "frequency_inc_hz": (350e6-50e6)/100,
        "phase_centre_ra_deg": 0,
        "phase_centre_dec_deg": 0,
        "num_time_steps": size_time,
        "start_time_utc": "01-01-2000 00:00:00.000",
        "length": "2:00:00.000"
    },
    "telescope": {
        "input_directory": "/lustre/work/pdl17432/udl66be3c/tree_simulations/parameters/SKA-LOW-AAstar.ska-ost-array-config-2.3.1.tm"
    },
    "interferometer": {
        "max_time_samples_per_block": size_time,
        "max_channels_per_block": size_chan,
        "zarr_filename": "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/example.zarr",
        #"ms_filename": "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/example.ms",
        #"oskar_vis_filename" : "/lustre/work/pdl17432/udl66be3c/OSKAR-master_internode_transfer/example.vis",
        "channel_bandwidth_hz": 1e6,
        "time_average_sec": 40
    }
}
settings = oskar.SettingsTree("oskar_sim_interferometer")
settings.from_dict(params)

'''
precision = "single"
if precision == "single":
    settings["simulator/double_precision"] = False


sky_data = numpy.array([
        [20.0, -30.0, 1, 0, 0, 0, 100.0e6, -0.7, 0, 0, 0, 0],
        [20.0, -30.5, 3, 2, 2, 0, 100.0e6, -0.7, 0, 0, 0, 0],
        [20.5, -30.5, 3, 0, 0, 2, 100.0e6, -0.7, 0, 0, 0, 0]])
sky = oskar.Sky.from_array(sky_data, precision)  # Pass precision here.
'''

sim = oskar.Interferometer(settings=settings)
#sim.set_sky_model(sky)
sim.run()

'''
imager = oskar.Imager(precision)
imager.set(fov_deg=4, image_size=512)
imager.set(input_file="example2.vis", output_root="example")
output = imager.run(return_images=1)
image = output["images"][0]

im = plt.imshow(image, cmap="jet")
plt.gca().invert_yaxis()
plt.colorbar(im)
plt.savefig("%s.png" % imager.output_root)
plt.close("all")
'''
