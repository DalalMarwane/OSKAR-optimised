/***************************************************************************
* Copyright (c) Wolf Vollprecht, Sylvain Corlay and Johan Mabille          *
* Copyright (c) QuantStack                                                 *
*                                                                          *
* Distributed under the terms of the BSD 3-Clause License.                 *
*                                                                          *
* The full license is in the file LICENSE, distributed with this software. *
****************************************************************************/

#ifndef XTENSOR_ZARR_ARRAY_HPP
#define XTENSOR_ZARR_ARRAY_HPP

#include <utility>
#include <string>
#include <algorithm>
#include "nlohmann/json.hpp"
#include "zarray/zarray.hpp"
#include "xtensor-io/xio_binary.hpp"
#include "xzarr_chunked_array.hpp"
#include "xzarr_common.hpp"

namespace xt
{
    template <class store_type, class shape_type, class C>
    zarray create_zarr_array(
        store_type store,
        const std::string& path,
        shape_type shape,
        shape_type chunk_shape,
        const std::string& dtype,
        char chunk_memory_layout,
        char chunk_separator,
        const C& compressor,
        const nlohmann::json& attrs,
        std::size_t chunk_pool_size,
        const nlohmann::json& fill_value,
        const std::size_t zarr_version_major)
    {
        nlohmann::json j;
        nlohmann::json compressor_config;

//        fprintf(
//            stderr,
//            "[ZARR TRACE] create_zarr_array: entered, path=%s, dtype=%s\n",
//            path.c_str(),
//            dtype.c_str());

        switch (zarr_version_major)
        {
            case 3:
            {
                if (chunk_separator == 0)
                {
                    chunk_separator = '/';
                }

                /*
                 * =========================================================
                 * Zarr v3 array metadata
                 * =========================================================
                 *
                 * OSKAR provides NumPy-style dtype strings such as:
                 *
                 *   <f4
                 *   <f8
                 *   <c8
                 *   |b1
                 *   <i8
                 *   <U1
                 *   <U2
                 *   <U5
                 *   <U64
                 *
                 * Zarr v3 uses its own data_type representation and
                 * requires a valid JSON fill_value for each data type.
                 */

                j["shape"] = shape;

                /*
                 * Floating point
                 */
                if (dtype == "<f4")
                {
                    j["data_type"] = "float32";
                    j["fill_value"] = 0.0;
                }
                else if (dtype == "<f8")
                {
                    j["data_type"] = "float64";
                    j["fill_value"] = 0.0;
                }

                /*
                 * Complex
                 *
                 * Zarr 3 represents a complex scalar as:
                 *
                 *     [real, imaginary]
                 */
                else if (dtype == "<c8")
                {
                    j["data_type"] = "complex64";
                    j["fill_value"] = {0.0, 0.0};
                }

                /*
                 * Boolean
                 */
                else if (dtype == "|b1")
                {
                    j["data_type"] = "bool";
                    j["fill_value"] = false;
                }

                /*
                 * Integer
                 */
                else if (dtype == "<i8")
                {
                    j["data_type"] = "int64";
                    j["fill_value"] = 0;
                }

                /*
                 * Fixed-length Unicode strings.
                 *
                 * NumPy:
                 *
                 *     <U1  = 1 UTF-32 character = 4 bytes
                 *     <U2  = 2 UTF-32 characters = 8 bytes
                 *     <U5  = 5 UTF-32 characters = 20 bytes
                 *     <U64 = 64 UTF-32 characters = 256 bytes
                 *
                 * Zarr 3.1.6 represents these as:
                 *
                 * {
                 *     "name": "fixed_length_utf32",
                 *     "configuration": {
                 *         "length_bytes": ...
                 *     }
                 * }
                 */
                else if (dtype.size() >= 2 &&
                         dtype.substr(0, 2) == "<U")
                {
                    const std::size_t length =
                        static_cast<std::size_t>(
                            std::stoul(dtype.substr(2)));

                    j["data_type"]["name"] =
                        "fixed_length_utf32";

                    j["data_type"]["configuration"]["length_bytes"] =
                        length * 4;

                    j["fill_value"] = "";
                }

                /*
                 * Fallback.
                 *
                 * Keep the existing dtype/fill_value behaviour for any
                 * dtype that has not yet been explicitly mapped.
                 */
                else
                {
                    j["data_type"] = dtype;
                    j["fill_value"] = fill_value;
                }

                /*
                 * Zarr v3 chunk grid.
                 */
                j["chunk_grid"]["name"] = "regular";

                j["chunk_grid"]["configuration"]["chunk_shape"] =
                    chunk_shape;

                /*
                 * Zarr v3 chunk-key encoding.
                 */
                j["chunk_key_encoding"]["name"] = "default";

                j["chunk_key_encoding"]["configuration"]["separator"] =
                    std::string(1, chunk_separator);

                /*
                 * Our xtensor-zarr binary handler stores raw
                 * little-endian bytes.
                 *
                 * Therefore the corresponding Zarr v3 codec is "bytes".
                 */
                j["codecs"] = nlohmann::json::array();

                nlohmann::json bytes_codec;

                bytes_codec["name"] = "bytes";

                bytes_codec["configuration"]["endian"] =
                    "little";

                j["codecs"].push_back(bytes_codec);

                /*
                 * Zarr v3 attributes.
                 */
/*
 * Xarray requires dimension_names for Zarr v3 arrays.
 */
if (path.find("/correlated_xds/VISIBILITY") != std::string::npos ||
    path.find("/correlated_xds/FLAG") != std::string::npos ||
    path.find("/correlated_xds/WEIGHT") != std::string::npos)
{
    j["dimension_names"] = {
        "time",
        "baseline_id",
        "frequency",
        "polarization"
    };
}
else if (path.find("/correlated_xds/UVW") != std::string::npos)
{
    j["dimension_names"] = {
        "time",
        "baseline_id",
        "uvw_label"
    };
}
else if (path.find("/correlated_xds/TIME_CENTROID") != std::string::npos ||
         path.find("/correlated_xds/EFFECTIVE_INTEGRATION_TIME") != std::string::npos)
{
    j["dimension_names"] = {
        "time",
        "baseline_id"
    };
}
else if (path.find("/correlated_xds/time") != std::string::npos)
{
    j["dimension_names"] = {"time"};
}
else if (path.find("/correlated_xds/frequency") != std::string::npos)
{
    j["dimension_names"] = {"frequency"};
}
else if (path.find("/correlated_xds/baseline_id") != std::string::npos ||
         path.find("/correlated_xds/baseline_antenna1_name") != std::string::npos ||
         path.find("/correlated_xds/baseline_antenna2_name") != std::string::npos)
{
    j["dimension_names"] = {"baseline_id"};
}
else if (path.find("/correlated_xds/polarization") != std::string::npos)
{
    j["dimension_names"] = {"polarization"};
}
else if (path.find("/correlated_xds/uvw_label") != std::string::npos)
{
    j["dimension_names"] = {"uvw_label"};
}
else if (path.find("/antenna_xds/antenna_name") != std::string::npos ||
         path.find("/antenna_xds/ANTENNA_DISH_DIAMETER") != std::string::npos ||
         path.find("/antenna_xds/mount") != std::string::npos ||
         path.find("/antenna_xds/station") != std::string::npos ||
         path.find("/antenna_xds/telescope_name") != std::string::npos)
{
    j["dimension_names"] = {"antenna_name"};
}
else if (path.find("/antenna_xds/ANTENNA_POSITION") != std::string::npos)
{
    j["dimension_names"] = {
        "antenna_name",
        "cartesian_pos_label"
    };
}
else if (path.find("/antenna_xds/ANTENNA_RECEPTOR_ANGLE") != std::string::npos ||
         path.find("/antenna_xds/polarization_type") != std::string::npos)
{
    j["dimension_names"] = {
        "antenna_name",
        "receptor_label"
    };
}
else if (path.find("/antenna_xds/cartesian_pos_label") != std::string::npos)
{
    j["dimension_names"] = {"cartesian_pos_label"};
}
else if (path.find("/antenna_xds/receptor_label") != std::string::npos)
{
    j["dimension_names"] = {"receptor_label"};
}

		j["attributes"] = attrs;

                /*
                 * Zarr metadata identification.
                 */
                j["zarr_format"] = 3;
                j["node_type"] = "array";

                /*
                 * No storage transformers.
                 */
                j["storage_transformers"] =
                    nlohmann::json::array();

                break;
            }

            case 2:
            {
                /*
                 * =========================================================
                 * Zarr v2 array metadata
                 * =========================================================
                 *
                 * Keep the existing Zarr v2 behaviour unchanged.
                 */

                j["chunks"] = chunk_shape;

                if (chunk_separator == 0)
                {
                    chunk_separator = '.';
                }
                else
                {
                    j["dimension_separator"] =
                        std::string(1, chunk_separator);
                }

                j["dtype"] = dtype;

                j["order"] =
                    std::string(1, chunk_memory_layout);

                if (compressor.name == "binary")
                {
                    j["compressor"] =
                        nlohmann::json();
                }
                else
                {
                    compressor.write_to(compressor_config);

                    j["compressor"] =
                        compressor_config;

                    j["compressor"]["id"] =
                        compressor.name;
                }

                j["filters"] =
                    nlohmann::json();

                j["zarr_format"] = 2;

                break;
            }

            default:
                break;
        }

        /*
         * Keep shape available for both Zarr versions.
         *
         * IMPORTANT:
         *
         * Do NOT write:
         *
         *     j["fill_value"] = fill_value;
         *
         * here.
         *
         * For Zarr v3 the value above was already converted to a valid
         * dtype-specific JSON scalar. Reassigning it here would overwrite
         * it with the original null value.
         */
        j["shape"] = shape;

        std::string full_path;

        switch (zarr_version_major)
        {
            case 3:
            {
//               fprintf(
//                    stderr,
//                    "[ZARR TRACE] about to write metadata, "
//                    "zarr_version=%zu\n",
//                    zarr_version_major);

                /*
                 * Standard Zarr v3 metadata location:
                 *
                 *     <array_path>/zarr.json
                 */
                std::string metadata_path =
                    path + "/zarr.json";

                /*
                 * OSKAR paths commonly begin with '/'.
                 * The store expects a relative key.
                 */
                if (!metadata_path.empty() &&
                    metadata_path.front() == '/')
                {
                    metadata_path.erase(0, 1);
                }

                store[metadata_path] =
                    j.dump(4);

//                fprintf(
//                    stderr,
//                    "[ZARR TRACE] metadata written successfully\n");

                /*
                 * Data chunks remain under the existing path convention
                 * used by this xtensor-zarr implementation.
                 *
                 * NOTE:
                 * get_zarr_array() currently uses a different read path
                 * convention (/data/root + path). We leave that unchanged
                 * for now because the current issue is metadata parsing.
                 */
                full_path =
                    store.get_root() + path;

                break;
            }

            case 2:
            {
//               fprintf(
//                    stderr,
//                    "[ZARR TRACE] about to write metadata, "
//                    "zarr_version=%zu\n",
//                    zarr_version_major);

                store[path + "/.zarray"] =
                    j.dump(4);

//                fprintf(
//                    stderr,
//                    "[ZARR TRACE] metadata written successfully\n");

                full_path =
                    store.get_root() + '/' + path;

                if (!attrs.empty())
                {
                    store[path + "/.zattrs"] =
                        attrs.dump(4);
                }

                break;
            }

            default:
                break;
        }

//        fprintf(
//            stderr,
//            "[ZARR TRACE] about to call "
//            "xchunked_array_factory::build\n");

        return xchunked_array_factory<store_type>::build(
            store,
            compressor.name,
            dtype,
            chunk_memory_layout,
            shape,
            chunk_shape,
            full_path,
            chunk_separator,
            attrs,
            compressor_config,
            chunk_pool_size,
            fill_value,
            zarr_version_major);
    }


    template <class store_type>
    zarray get_zarr_array(
        store_type store,
        const std::string& path,
        std::size_t chunk_pool_size,
        const std::size_t zarr_version_major)
    {
        std::string s;
        nlohmann::json attrs;

        std::vector<std::string> keys;
        std::vector<std::string> prefixes;

        switch (zarr_version_major)
        {
            case 3:
            {
                /*
                 * =========================================================
                 * Zarr v3 metadata
                 * =========================================================
                 *
                 * Standard location:
                 *
                 *     <array_path>/zarr.json
                 *
                 * Previously this code read:
                 *
                 *     meta/root<path>.array.json
                 *
                 * which was the custom metadata layout.
                 */
                std::string metadata_path =
                    path + "/zarr.json";

                if (!metadata_path.empty() &&
                    metadata_path.front() == '/')
                {
                    metadata_path.erase(0, 1);
                }

                s = store[metadata_path];

                break;
            }

            case 2:
            {
                /*
                 * Standard Zarr v2 array metadata.
                 */
                s = store[path + "/.zarray"];

                store.list_dir(
                    path,
                    keys,
                    prefixes);

                if (std::count(
                        keys.begin(),
                        keys.end(),
                        ".zattrs"))
                {
                    attrs =
                        std::string(
                            store[path + "/.zattrs"]);
                }

                break;
            }

            default:
                break;
        }

        auto j =
            nlohmann::json::parse(s);

        auto json_shape =
            j["shape"];

        nlohmann::json json_chunk_shape;

        std::string dtype;
        std::string chunk_memory_layout;
        std::string compressor;
        nlohmann::json compressor_config;
        std::string chunk_separator;
        std::string full_path;

        switch (zarr_version_major)
        {
            case 3:
            {
                /*
                 * =========================================================
                 * Zarr v3 metadata parsing
                 * =========================================================
                 */

                /*
                 * Zarr v3 chunk shape.
                 */
                json_chunk_shape =
                    j["chunk_grid"]
                     ["configuration"]
                     ["chunk_shape"];

                /*
                 * Zarr v3 data type.
                 *
                 * For standard scalar types this is a string:
                 *
                 *     "float32"
                 *     "float64"
                 *     "complex64"
                 *     "bool"
                 *     "int64"
                 *
                 * Fixed-length UTF-32 is represented as an object.
                 */
                if (j["data_type"].is_string())
                {
                    dtype =
                        j["data_type"].get<std::string>();
                }
                else
                {
                    /*
                     * The current xchunked_array_factory expects a
                     * string dtype. Keep the JSON representation as a
                     * serialized string for now.
                     */
                    dtype =
                        j["data_type"].dump();
                }

                /*
                 * Zarr v3 does not have the Zarr v2 "order" field.
                 *
                 * The existing xchunked_array_factory still expects
                 * a memory-layout character, so use C-order here.
                 */
                chunk_memory_layout =
                    "C";

                /*
                 * Our Zarr v3 writer uses the raw binary "bytes" codec.
                 *
                 * Internally xtensor-zarr identifies this as the
                 * "binary" compressor/handler.
                 */
                compressor =
                    "binary";

                /*
                 * Read the chunk-key separator from:
                 *
                 * chunk_key_encoding.configuration.separator
                 */
                if (j.contains("chunk_key_encoding") &&
                    j["chunk_key_encoding"].contains(
                        "configuration") &&
                    j["chunk_key_encoding"]
                        ["configuration"]
                        .contains("separator"))
                {
                    chunk_separator =
                        j["chunk_key_encoding"]
                            ["configuration"]
                            ["separator"]
                            .get<std::string>();
                }
                else
                {
                    chunk_separator =
                        "/";
                }

                /*
                 * Keep the existing data path convention used by
                 * xchunked_array_factory for Zarr v3.
                 */
                full_path =
                    store.get_root() +
                    "/data/root" +
                    path;

                /*
                 * Zarr v3 attributes are stored directly in zarr.json.
                 */
                if (j.contains("attributes"))
                {
                    attrs =
                        j["attributes"];
                }

                break;
            }

            case 2:
            {
                /*
                 * =========================================================
                 * Zarr v2 metadata parsing
                 * =========================================================
                 */

                json_chunk_shape =
                    j["chunks"];

                dtype =
                    j["dtype"];

                chunk_memory_layout =
                    j["order"];

                if (j["compressor"].is_null())
                {
                    compressor =
                        "binary";
                }
                else
                {
                    compressor =
                        j["compressor"]["id"];

                    compressor_config =
                        j["compressor"];

                    compressor_config.erase("id");
                }

                if (j.contains("dimension_separator"))
                {
                    chunk_separator =
                        j["dimension_separator"];
                }
                else
                {
                    chunk_separator =
                        ".";
                }

                full_path =
                    store.get_root() +
                    '/' +
                    path;

                break;
            }

            default:
                break;
        }

        /*
         * Convert JSON shape to std::vector<std::size_t>.
         */
        std::vector<std::size_t> shape(
            json_shape.size());

        std::vector<std::size_t> chunk_shape(
            json_chunk_shape.size());

        std::transform(
            json_shape.begin(),
            json_shape.end(),
            shape.begin(),
            [](nlohmann::json& size) -> int
            {
                return stoi(size.dump());
            });

        std::transform(
            json_chunk_shape.begin(),
            json_chunk_shape.end(),
            chunk_shape.begin(),
            [](nlohmann::json& size) -> int
            {
                return stoi(size.dump());
            });

        return xchunked_array_factory<store_type>::build(
            store,
            compressor,
            dtype,
            chunk_memory_layout[0],
            shape,
            chunk_shape,
            full_path,
            chunk_separator[0],
            attrs,
            compressor_config,
            chunk_pool_size,
            j["fill_value"],
            zarr_version_major);
    }
}

#endif
