/***************************************************************************
* Copyright (c) Wolf Vollprecht, Sylvain Corlay and Johan Mabille          *
* Copyright (c) QuantStack                                                 *
*                                                                          *
* Distributed under the terms of the BSD 3-Clause License.                 *
*                                                                          *
* The full license is in the file LICENSE, distributed with this software. *
****************************************************************************/

#ifndef XTENSOR_ZARR_UNICODE_HPP
#define XTENSOR_ZARR_UNICODE_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

namespace xt
{

    /*
     * Representation of a fixed-width Zarr/NumPy Unicode element.
     *
     * For example:
     *
     *     <U2   -> zarr_unicode<2>
     *     <U64  -> zarr_unicode<64>
     *
     * Each Unicode code point is represented by one uint32_t.
     *
     * Therefore:
     *
     *     sizeof(zarr_unicode<2>)  = 2  * 4 = 8 bytes
     *     sizeof(zarr_unicode<64>) = 64 * 4 = 256 bytes
     *
     * This is a POD-like fixed-size object, which allows the existing
     * xtensor-io binary machinery to write it as raw bytes.
     */
    template <std::size_t N>
    struct zarr_unicode
    {
        std::uint32_t data[N];

        /*
         * Default constructor.
         *
         * All Unicode code points are initialized to zero.
         * Zero is the UTF-32 representation of the string terminator
         * / unused part of the fixed-width string.
         */
        zarr_unicode()
            : data{}
        {
        }

        /*
         * xtensor/xfile_array may initialize an element using an integer.
         *
         * In particular:
         *
         *     zarr_unicode<2>(0)
         *
         * represents an empty string.
         */
        zarr_unicode(int value)
            : data{}
        {
            if (value != 0)
            {
                data[0] = static_cast<std::uint32_t>(value);
            }
        }

        /*
         * Equality comparison.
         */
        bool operator==(const zarr_unicode<N>& other) const
        {
            for (std::size_t i = 0; i < N; ++i)
            {
                if (data[i] != other.data[i])
                {
                    return false;
                }
            }

            return true;
        }

        /*
         * Inequality comparison.
         */
        bool operator!=(const zarr_unicode<N>& other) const
        {
            return !(*this == other);
        }
    };


    /*
     * Stream output.
     *
     * This is mainly needed by xtensor's debugging/printing machinery.
     *
     * The binary representation written by xtensor-io is still the raw
     * uint32_t data[] buffer.
     */
    template <std::size_t N>
    inline std::ostream& operator<<(
            std::ostream& os,
            const zarr_unicode<N>& value)
    {
        os << "\"";

        for (std::size_t i = 0; i < N && value.data[i] != 0; ++i)
        {
            const std::uint32_t c = value.data[i];

            /*
             * For now, print ASCII characters directly.
             *
             * For non-ASCII Unicode code points, print '?'.
             *
             * This only affects human-readable/debug output.
             * It does NOT affect the binary data written to Zarr.
             */
            if (c < 128)
            {
                os << static_cast<char>(c);
            }
            else
            {
                os << "?";
            }
        }

        os << "\"";

        return os;
    }


    /*
     * Convert a JSON string into a fixed-width Unicode object.
     *
     * The JSON metadata gives us a std::string.
     *
     * This implementation currently handles ASCII directly.
     *
     * Example:
     *
     *     "XX"
     *
     * becomes:
     *
     *     data[0] = 'X'
     *     data[1] = 'X'
     *
     * For non-ASCII UTF-8 input, this first implementation stores the
     * UTF-8 bytes as individual values. A proper UTF-8 -> UTF-32 decoder
     * can be added later if non-ASCII MSv4 metadata requires it.
     */
    template <std::size_t N>
    inline zarr_unicode<N> zarr_unicode_from_string(
            const std::string& s)
    {
        zarr_unicode<N> value;

        const std::size_t n =
            std::min<std::size_t>(s.size(), N);

        for (std::size_t i = 0; i < n; ++i)
        {
            value.data[i] =
                static_cast<std::uint32_t>(
                    static_cast<unsigned char>(s[i])
                );
        }

        return value;
    }


    /*
     * Convenient aliases for the Unicode widths currently encountered
     * in the MSv4 metadata.
     */
    using zarr_u2 = zarr_unicode<2>;
    using zarr_u64 = zarr_unicode<64>;

} // namespace xt

#endif
