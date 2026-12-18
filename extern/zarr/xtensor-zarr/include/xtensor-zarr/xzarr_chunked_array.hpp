/***************************************************************************
* Copyright (c) Wolf Vollprecht, Sylvain Corlay and Johan Mabille          *
* Copyright (c) QuantStack                                                 *
*                                                                          *
* Distributed under the terms of the BSD 3-Clause License.                 *
*                                                                          *
* The full license is in the file LICENSE, distributed with this software. *
****************************************************************************/

#ifndef XTENSOR_ZARR_CHUNKED_ARRAY_HPP
#define XTENSOR_ZARR_CHUNKED_ARRAY_HPP

#include <array>
#include <cstdint>
#include <complex>
#include <stdio.h>

#include "xtensor/xchunked_array.hpp"
#include "zarray/zarray.hpp"
#include "xzarr_common.hpp"
#include "xzarr_unicode.hpp"
#include "xzarr_compressor.hpp"

namespace xt
{

    /*
     * Build a chunked array for a specific data type.
     */
    template <class store_type, class data_type>
    zarray build_chunked_array_with_dtype(
            store_type& store,
            const std::string& compressor,
            char chunk_memory_layout,
            std::vector<std::size_t>& shape,
            std::vector<std::size_t>& chunk_shape,
            const std::string& path,
            char separator,
            const nlohmann::json& attrs,
            char endianness,
            nlohmann::json& config,
            std::size_t chunk_pool_size,
            const nlohmann::json& fill_value_json,
            std::size_t zarr_version)
    {
        return xcompressor_factory<
            store_type,
            data_type
        >::build(
            store,
            compressor,
            chunk_memory_layout,
            shape,
            chunk_shape,
            path,
            separator,
            attrs,
            endianness,
            config,
            chunk_pool_size,
            fill_value_json,
            zarr_version
        );
    }


    /*
     * Factory used to translate Zarr dtype strings into C++ data types.
     */
    template <class store_type>
    class xchunked_array_factory
    {
    public:

        template <class data_type>
        static void add_dtype(const std::string& name)
        {
            auto fun = instance().m_builders.find(name);

            if (fun != instance().m_builders.end())
            {
                XTENSOR_THROW(
                    std::runtime_error,
                    "Data type already registered: "
                    + std::string(name)
                );
            }

            instance().m_builders.insert(
                std::make_pair(
                    name,
                    &build_chunked_array_with_dtype<
                        store_type,
                        data_type
                    >
                )
            );
        }


        static zarray build(
                store_type& store,
                const std::string& compressor,
                const std::string& dtype,
                char chunk_memory_layout,
                std::vector<std::size_t>& shape,
                std::vector<std::size_t>& chunk_shape,
                const std::string& path,
                char separator,
                const nlohmann::json& attrs,
                nlohmann::json& config,
                std::size_t chunk_pool_size,
                const nlohmann::json& fill_value_json,
                std::size_t zarr_version)
        {
            std::string dtype_noendian = dtype;

            char endianness = dtype[0];


            /*
             * Remove the endian marker.
             *
             * For example:
             *
             *     <i8 -> i8
             *     <U64 -> U64
             *     <U2 -> U2
             */
            if ((dtype[0] == '<') || (dtype[0] == '>'))
            {
                dtype_noendian = dtype.substr(1);
            }


            /*
             * Handle the "|" endian marker used by bool.
             *
             * Example:
             *
             *     |b1 -> bool
             */
            else if (dtype[0] == '|')
            {
                dtype_noendian = dtype.substr(1);

                if (dtype_noendian == "b1")
                {
                    dtype_noendian = "bool";
                }
            }

/*
            fprintf(
                stderr,
                "[ZARR FACTORY] before instance()\n"
            );

            fprintf(
                stderr,
                "[ZARR FACTORY] before find(), dtype=%s\n",
                dtype_noendian.c_str()
            );
*/
	    for (const auto& item : instance().m_builders)
		{
/*		    fprintf(
		        stderr,
		        "[ZARR FACTORY] registered key = '%s'\n",
		        item.first.c_str()
		    );
*/
	    } 

            auto fun =
                instance().m_builders.find(dtype_noendian);

	    /*
            fprintf(
                stderr,
                "[ZARR FACTORY] after find()\n"
            );
            */

            if (fun != instance().m_builders.end())
            {
		/*
                fprintf(
                    stderr,
                    "[ZARR FACTORY] dtype found, before builder call\n"
                );
		*/
                zarray z =
                    (fun->second)(
                        store,
                        compressor,
                        chunk_memory_layout,
                        shape,
                        chunk_shape,
                        path,
                        separator,
                        attrs,
                        endianness,
                        config,
                        chunk_pool_size,
                        fill_value_json,
                        zarr_version
                    );
		/*
                fprintf(
                    stderr,
                    "[ZARR FACTORY] builder call returned\n"
                );
 		*/
                return z;
            }


            /*
             * Unknown dtype.
             */
            else
            {
                XTENSOR_THROW(
                    std::runtime_error,
                    "Unknown data type: " + dtype
                );
            }
        }


    private:

        using self_type = xchunked_array_factory;


        static self_type& instance()
        {
            static self_type instance;
            return instance;
        }


        xchunked_array_factory()
        {
            /*
             * bool
             */
            m_builders.insert(
                std::make_pair(
                    "bool",
                    &build_chunked_array_with_dtype<
                        store_type,
                        bool
                    >
                )
            );


            /*
             * signed integer
             */
            m_builders.insert(
                std::make_pair(
                    "i1",
                    &build_chunked_array_with_dtype<
                        store_type,
                        int8_t
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "i2",
                    &build_chunked_array_with_dtype<
                        store_type,
                        int16_t
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "i4",
                    &build_chunked_array_with_dtype<
                        store_type,
                        int32_t
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "i8",
                    &build_chunked_array_with_dtype<
                        store_type,
                        int64_t
                    >
                )
            );


            /*
             * unsigned integer
             */
            m_builders.insert(
                std::make_pair(
                    "u1",
                    &build_chunked_array_with_dtype<
                        store_type,
                        uint8_t
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "u2",
                    &build_chunked_array_with_dtype<
                        store_type,
                        uint16_t
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "u4",
                    &build_chunked_array_with_dtype<
                        store_type,
                        uint32_t
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "u8",
                    &build_chunked_array_with_dtype<
                        store_type,
                        uint64_t
                    >
                )
            );


            /*
             * float
             */
            m_builders.insert(
                std::make_pair(
                    "f2",
                    &build_chunked_array_with_dtype<
                        store_type,
                        xtl::half_float
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "f4",
                    &build_chunked_array_with_dtype<
                        store_type,
                        float
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "f8",
                    &build_chunked_array_with_dtype<
                        store_type,
                        double
                    >
                )
            );


            /*
             * complex
             */
            m_builders.insert(
                std::make_pair(
                    "c8",
                    &build_chunked_array_with_dtype<
                        store_type,
                        std::complex<float>
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "c16",
                    &build_chunked_array_with_dtype<
                        store_type,
                        std::complex<double>
                    >
                )
            );


            /*
             * Fixed-width Unicode.
             *
             * Zarr/NumPy dtype:
             *
             *     <U2
             *     <U64
             *
             * After removing '<':
             *
             *     U2
             *     U64
             *
             * We register each width with the corresponding C++ object
             * whose size matches the Unicode width.
             */
            m_builders.insert(
	        std::make_pair(
	           "U1",
	            &build_chunked_array_with_dtype<
	            store_type,
	            zarr_unicode<1>
	        >
	        )
	    );

	    m_builders.insert(
                std::make_pair(
                    "U2",
                    &build_chunked_array_with_dtype<
                        store_type,
                        zarr_u2
                    >
                )
            );

            m_builders.insert(
                std::make_pair(
                    "U64",
                    &build_chunked_array_with_dtype<
                        store_type,
                        zarr_u64
                    >
                )
            );

	    m_builders.insert(
	        std::make_pair(
	             "U5",
	             &build_chunked_array_with_dtype<
	                 store_type,
	                 zarr_unicode<5>
	             >
   		   )
		);

            /*
            fprintf(
                stderr,
                "[ZARR FACTORY] registered Unicode U2 and U64, "
                "builder count=%zu\n",
                m_builders.size()
            );
	    */
        }


        std::map<
            std::string,
            zarray (*)(
                store_type& store,
                const std::string& compressor,
                char chunk_memory_layout,
                std::vector<std::size_t>& shape,
                std::vector<std::size_t>& chunk_shape,
                const std::string& path,
                char separator,
                const nlohmann::json& attrs,
                char endianness,
                nlohmann::json& config,
                std::size_t chunk_pool_size,
                const nlohmann::json& fill_value_json,
                std::size_t zarr_version
            )
        > m_builders;
    };

}

#endif
