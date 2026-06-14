#pragma once

#include <cmath>
#include <mdspan>
#include <fstream>
#include <charconv>
#include <concepts>
#include "types.hpp"
#include <string_view>

namespace txt_mat
{
    template <typename ElementType, typename Extents, typename Layout = std::layout_right, typename Accessor = std::default_accessor<ElementType>>
        requires std::is_floating_point_v<ElementType>
    void store_matrix(
        std::ostream &ostream,
        const MatShape &shape,
        std::mdspan<ElementType, Extents, Layout, Accessor> mat_buf,
        std::uint32_t precision,
        std::vector<char> &write_buf,
        char sep = ' ',
        std::string_view desc = {})
    {
        if (not desc.empty())
        {
            ostream << std::format("DESC:{}\n", desc);
        }

        const std::size_t elem_width = 16 + precision;
        const std::size_t rows = shape.extent(0);
        const std::size_t cols = shape.extent(1);

        write_buf.resize(rows * cols * elem_width);
        char *write_curr = write_buf.begin().base();
        char *write_end = write_buf.end().base();

        for (std::size_t r = 0; r < rows; ++r)
        {
            for (std::size_t c = 0; c < cols; ++c)
            {
                const ElementType value = mat_buf[r, c];

                if (false == std::signbit(value))
                {
                    *write_curr++ = ' ';
                }

                auto [write_next, errc] = std::to_chars(write_curr, write_end, value, std::chars_format::scientific, precision);
                if (errc != std::errc{})
                {
                    const std::error_code err_code = std::make_error_code(errc);
                    throw std::runtime_error(err_code.message());
                }

                write_curr = write_next;
                *write_curr++ = (c < cols - 1) ? sep : '\n';
            }
        }
        *write_curr++ = '\n';
        ostream.write(write_buf.data(), std::distance(write_buf.data(), write_curr));
    }
}