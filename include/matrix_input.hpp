#pragma once

#include <cctype>
#include <string>
#include <vector>
#include <cstdint>
#include <fstream>
#include "types.hpp"
#include "fast_float/fast_float.h"

namespace txt_mat
{
    template <typename ElementType, typename Extents, typename Layout = std::layout_right, typename Accessor = std::default_accessor<ElementType>>
    void load_matrix(
        std::ifstream &istream,
        MatShape &shape,
        std::mdspan<ElementType, Extents, Layout, Accessor> mat_buf)
    {
        std::string line;

        do
        {
            std::getline(istream, line);
        } while ((line.size() == 0) or (line.starts_with("DESC:")));

        std::uint32_t rows{0};
        std::uint32_t cols{0};

        do
        {
            const char *line_curr = line.cbegin().base();
            const char *line_end = line.cend().base();
            std::uint32_t curr_col{0};

            while (line_curr < line_end)
            {
                if ((*line_curr == ',') or (*line_curr == ' '))
                {
                    ++line_curr;
                    continue;
                }

                auto [line_next, errc] = fast_float::from_chars(line_curr, line_end, mat_buf[rows, curr_col]);

                if (errc != std::errc{})
                {
                    const std::error_code err_code = std::make_error_code(errc);
                    throw std::runtime_error(err_code.message());
                }

                line_curr = line_next;
                ++curr_col;
            }

            if (rows == 0)
            {
                cols = curr_col;
            }
            else if (cols != curr_col)
            {
                throw std::runtime_error("Different rows have different columns!");
            }

            ++rows;
            std::getline(istream, line);
        } while ((not istream.eof()) and (line.size() != 0));

        shape = MatShape{rows, cols};
    }
}