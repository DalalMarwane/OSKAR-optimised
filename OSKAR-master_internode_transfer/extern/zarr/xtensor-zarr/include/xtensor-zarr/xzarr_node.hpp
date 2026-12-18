/***************************************************************************
* Copyright (c) Wolf Vollprecht, Sylvain Corlay and Johan Mabille          *
* Copyright (c) QuantStack                                                 *
*                                                                          *
* Distributed under the terms of the BSD 3-Clause License.                 *
*                                                                          *
* The full license is in the file LICENSE, distributed with this software. *
****************************************************************************/

#ifndef XTENSOR_ZARR_NODE_HPP
#define XTENSOR_ZARR_NODE_HPP

#include "nlohmann/json.hpp"
#include "xzarr_array.hpp"
#include "xzarr_group.hpp"
#include "xzarr_common.hpp"

namespace xt
{
    enum class xzarr_node_type
    {
        implicit_group,
        explicit_group,
        array
    };


    inline bool endswith(
        const std::string& str,
        const std::string& end)
    {
        if (str.length() >= end.length())
        {
            return (
                0 == str.compare(
                    str.length() - end.length(),
                    end.length(),
                    end));
        }
        else
        {
            return false;
        }
    }


    template <class store_type>
    class xzarr_node
    {
    public:
        xzarr_node(
            store_type& store,
            const std::string& path,
            const std::size_t zarr_version_major);

        xzarr_group<store_type> create_group(
            const std::string& name,
            const nlohmann::json& attrs = nlohmann::json::object(),
            const nlohmann::json& extensions = nlohmann::json::array());

        template <
            class shape_type,
            class O = xzarr_create_array_options<xio_binary_config>>
        zarray create_array(
            const std::string& name,
            shape_type shape,
            shape_type chunk_shape,
            const std::string& dtype,
            O o = O());

        zarray get_array(std::size_t chunk_pool_size = 1);

        xzarr_group<store_type> get_group();

        nlohmann::json get_children();

        nlohmann::json get_nodes();

        xzarr_node<store_type> operator[](const std::string& name);

        bool is_group();

        bool is_array();


    private:
        store_type& m_store;
        nlohmann::json m_json;
        std::string m_path;
        xzarr_node_type m_node_type;
        std::size_t m_zarr_version_major;
    };


    /*
     * Constructor
     *
     * For Zarr v3, each node has its own:
     *
     *     <node_path>/zarr.json
     *
     * and the metadata contains:
     *
     *     "node_type": "group"
     *
     * or:
     *
     *     "node_type": "array"
     *
     * This replaces the previous custom:
     *
     *     meta/root/<node>.group.json
     *     meta/root/<node>.array.json
     */
    template <class store_type>
    xzarr_node<store_type>::xzarr_node(
        store_type& store,
        const std::string& path,
        const std::size_t zarr_version_major)
        : m_store(store)
        , m_zarr_version_major(zarr_version_major)
    {
        m_path = path;

        /*
         * Internally paths are represented with a leading '/'.
         */
        if (m_path.empty() || m_path.front() != '/')
        {
            m_path = '/' + m_path;
        }

        /*
         * Remove trailing '/' characters.
         *
         * Do not reduce "/" itself to an empty string.
         */
        while (m_path.size() > 1 && m_path.back() == '/')
        {
            m_path.pop_back();
        }


        /*
         * ---------------------------------------------------------------
         * Zarr v3
         * ---------------------------------------------------------------
         *
         * Standard Zarr v3 node metadata is:
         *
         *     <node_path>/zarr.json
         */
        if (m_zarr_version_major == 3)
        {
            std::string file_path = m_path + "/zarr.json";

            /*
             * Store paths are relative to the store root.
             */
            if (!file_path.empty() && file_path.front() == '/')
            {
                file_path.erase(0, 1);
            }

            if (m_store[file_path].exists())
            {
                auto f = m_store[file_path];

                m_json = nlohmann::json::parse(
                    std::string(f));

                if (m_json.contains("node_type"))
                {
                    if (m_json["node_type"] == "array")
                    {
                        m_node_type = xzarr_node_type::array;
                    }
                    else if (m_json["node_type"] == "group")
                    {
                        m_node_type = xzarr_node_type::explicit_group;
                    }
                    else
                    {
                        m_node_type =
                            xzarr_node_type::implicit_group;
                    }
                }
                else
                {
                    /*
                     * A Zarr v3 node without node_type is treated
                     * as an implicit group for compatibility.
                     */
                    m_node_type =
                        xzarr_node_type::implicit_group;
                }
            }
            else
            {
                /*
                 * No zarr.json means that this path can still be an
                 * implicit group if children exist below it.
                 */
                m_node_type =
                    xzarr_node_type::implicit_group;
            }
        }
        /*
         * ---------------------------------------------------------------
         * Zarr v2
         * ---------------------------------------------------------------
         *
         * Preserve the original Zarr v2 behavior.
         */
        else if (m_zarr_version_major == 2)
        {
            std::string group_path = m_path + ".zgroup";

            if (!group_path.empty() && group_path.front() == '/')
            {
                group_path.erase(0, 1);
            }

            std::string array_path = m_path + "/.zarray";

            if (!array_path.empty() && array_path.front() == '/')
            {
                array_path.erase(0, 1);
            }

            if (m_store[group_path].exists())
            {
                m_node_type =
                    xzarr_node_type::explicit_group;
            }
            else if (m_store[array_path].exists())
            {
                m_node_type =
                    xzarr_node_type::array;
            }
            else
            {
                m_node_type =
                    xzarr_node_type::implicit_group;
            }
        }
        else
        {
            m_node_type =
                xzarr_node_type::implicit_group;
        }
    }


    template <class store_type>
    xzarr_group<store_type>
    xzarr_node<store_type>::create_group(
        const std::string& name,
        const nlohmann::json& attrs,
        const nlohmann::json& extensions)
    {
        m_node_type = xzarr_node_type::explicit_group;

        xzarr_group<store_type> g(
            m_store,
            m_path + '/' + name,
            m_zarr_version_major);

        return g.create_group(
            attrs,
            extensions);
    }


    template <class store_type>
    xzarr_group<store_type>
    xzarr_node<store_type>::get_group()
    {
        if (!is_group())
        {
            XTENSOR_THROW(
                std::runtime_error,
                "Node is not a group: " + m_path);
        }

        xzarr_group<store_type> g(
            m_store,
            m_path,
            m_zarr_version_major);

        return g;
    }


    template <class store_type>
    template <class shape_type, class O>
    zarray xzarr_node<store_type>::create_array(
        const std::string& name,
        shape_type shape,
        shape_type chunk_shape,
        const std::string& dtype,
        O o)
    {
        m_node_type = xzarr_node_type::array;

        return create_zarr_array(
            m_store,
            m_path + '/' + name,
            shape,
            chunk_shape,
            dtype,
            o.chunk_memory_layout,
            o.chunk_separator,
            o.compressor,
            o.attrs,
            o.chunk_pool_size,
            o.fill_value,
            m_zarr_version_major);
    }


    template <class store_type>
    zarray xzarr_node<store_type>::get_array(
        std::size_t chunk_pool_size)
    {
        if (!is_array())
        {
            XTENSOR_THROW(
                std::runtime_error,
                "Node is not an array: " + m_path);
        }

        return get_zarr_array(
            m_store,
            m_path,
            chunk_pool_size,
            m_zarr_version_major);
    }


    /*
     * Return the direct children of this node.
     *
     * For Zarr v3 we inspect the actual directory:
     *
     *     <node>/
     *
     * and identify children through their:
     *
     *     <child>/zarr.json
     *
     * metadata.
     */
    template <class store_type>
    nlohmann::json xzarr_node<store_type>::get_children()
    {
        nlohmann::json j;

        std::vector<std::string> keys;
        std::vector<std::string> prefixes;

        std::string full_path = m_path;

        /*
         * Store paths are relative to the root.
         */
        if (!full_path.empty() && full_path.front() == '/')
        {
            full_path.erase(0, 1);
        }

        if (!full_path.empty() && full_path.back() != '/')
        {
            full_path.push_back('/');
        }

        m_store.list_dir(
            full_path,
            keys,
            prefixes);


        /*
         * Prefixes represent directories below this node.
         *
         * For Zarr v3, determine whether the directory is an
         * explicit group or an implicit group by checking its
         * zarr.json.
         */
        for (const auto& prefix : prefixes)
        {
            std::string name = prefix;

            /*
             * list_dir() may return the prefix with a trailing '/'.
             */
            while (!name.empty() && name.back() == '/')
            {
                name.pop_back();
            }

            if (name.empty())
            {
                continue;
            }

            std::string child_path =
                full_path + name + "/zarr.json";

            if (m_store[child_path].exists())
            {
                auto f = m_store[child_path];

                nlohmann::json child_json =
                    nlohmann::json::parse(
                        std::string(f));

                if (child_json.contains("node_type") &&
                    child_json["node_type"] == "array")
                {
                    j[name] = "array";
                }
                else
                {
                    j[name] = "explicit_group";
                }
            }
            else
            {
                j[name] = "implicit_group";
            }
        }


        /*
         * Some stores may expose child zarr.json files as keys
         * rather than directory prefixes.
         */
        for (const auto& key : keys)
        {
            if (key == "zarr.json")
            {
                continue;
            }

            std::string name = key;

            /*
             * Ignore metadata/data files that are not direct
             * child nodes.
             */
            if (name.find('/') != std::string::npos)
            {
                continue;
            }

            std::string child_path =
                full_path + name;

            /*
             * A direct child array/group will normally appear as
             * a prefix. This branch handles stores where it appears
             * directly as a key.
             */
            if (m_store[child_path + "/zarr.json"].exists())
            {
                auto f =
                    m_store[child_path + "/zarr.json"];

                nlohmann::json child_json =
                    nlohmann::json::parse(
                        std::string(f));

                if (child_json.contains("node_type") &&
                    child_json["node_type"] == "array")
                {
                    j[name] = "array";
                }
                else
                {
                    j[name] = "explicit_group";
                }
            }
        }

        return j;
    }


    /*
     * Return nodes below this node.
     *
     * Unlike the old implementation, this no longer scans:
     *
     *     meta/root/*.array.json
     *     meta/root/*.group.json
     *
     * Instead it walks the actual Zarr hierarchy using zarr.json.
     */
    template <class store_type>
    nlohmann::json xzarr_node<store_type>::get_nodes()
    {
        nlohmann::json j;

        std::string full_path = m_path;

        if (!full_path.empty() && full_path.front() == '/')
        {
            full_path.erase(0, 1);
        }

        if (!full_path.empty() && full_path.back() != '/')
        {
            full_path.push_back('/');
        }


        /*
         * Get all keys below this node.
         */
        std::vector<std::string> keys =
            m_store.list_prefix(full_path);


        for (const auto& key : keys)
        {
            /*
             * We are interested in zarr.json files.
             */
            if (!endswith(key, "/zarr.json"))
            {
                continue;
            }

            /*
             * Remove the current node prefix.
             */
            std::string relative =
                key.substr(full_path.size());

            if (relative.empty())
            {
                continue;
            }

            /*
             * Remove the trailing "/zarr.json".
             */
            const std::string suffix = "/zarr.json";

            if (!endswith(relative, suffix))
            {
                continue;
            }

            relative.erase(
                relative.size() - suffix.size());

            if (relative.empty())
            {
                continue;
            }


            /*
             * Read the node metadata.
             */
            auto f = m_store[key];

            nlohmann::json node_json =
                nlohmann::json::parse(
                    std::string(f));


            /*
             * The first component of relative is the direct
             * child. Deeper components are descendants.
             */
            std::size_t slash =
                relative.find('/');

            std::string name;

            if (slash == std::string::npos)
            {
                name = relative;
            }
            else
            {
                name = relative.substr(0, slash);
            }


            /*
             * Explicit node.
             */
            if (slash == std::string::npos)
            {
                if (node_json.contains("node_type") &&
                    node_json["node_type"] == "array")
                {
                    j[name] = "array";
                }
                else
                {
                    j[name] = "explicit_group";
                }
            }
            /*
             * Descendant below an intermediate group.
             *
             * Make sure the intermediate path is represented
             * as an implicit group unless an explicit node was
             * already found.
             */
            else
            {
                std::string intermediate = name;

                if (j.find(intermediate) == j.end())
                {
                    j[intermediate] = "implicit_group";
                }
            }
        }

        return j;
    }


    template <class store_type>
    xzarr_node<store_type>
    xzarr_node<store_type>::operator[](
        const std::string& name)
    {
        return xzarr_node<store_type>(
            m_store,
            m_path + '/' + name,
            m_zarr_version_major);
    }


    template <class store_type>
    bool xzarr_node<store_type>::is_group()
    {
        return (
            m_node_type ==
                xzarr_node_type::explicit_group ||
            m_node_type ==
                xzarr_node_type::implicit_group);
    }


    template <class store_type>
    bool xzarr_node<store_type>::is_array()
    {
        return m_node_type == xzarr_node_type::array;
    }
}

#endif
