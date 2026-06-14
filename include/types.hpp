#pragma once

#include <mdspan>

namespace txt_mat
{
    using MatShape = std::extents<std::size_t, std::dynamic_extent, std::dynamic_extent>;
}