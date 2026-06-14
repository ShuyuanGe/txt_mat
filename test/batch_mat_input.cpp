#include <format>
#include <iostream>
#include "matrix_input.hpp"

int main(void)
{
    try
    {
        constexpr std::size_t MAT_NUM = 3;

        using MatElem = float;
        constexpr std::size_t MAX_ROWS = 32;
        constexpr std::size_t MAX_COLS = 32;
        using MatView = std::mdspan<MatElem, std::extents<std::size_t, MAX_ROWS, MAX_COLS>>;

        std::vector<MatElem> mat_buf(MAT_NUM * MAX_ROWS * MAX_COLS, 0);
        std::mdspan<MatElem, std::extents<std::size_t, std::dynamic_extent, MAX_ROWS, MAX_COLS>> all_mat_view{mat_buf.data(), MAT_NUM};
        std::vector<txt_mat::MatShape> shapes{MAT_NUM};

        std::ifstream file{"../../data/test_batch_mat_5x4x4.txt"};

        for (std::size_t mat_idx = 0; mat_idx < all_mat_view.extent(0); ++mat_idx)
        {
            txt_mat::load_matrix(file, shapes[mat_idx], MatView{&all_mat_view[mat_idx, 0, 0]});
            const std::size_t rows = shapes[mat_idx].extent(0);
            const std::size_t cols = shapes[mat_idx].extent(1);
            std::cout << std::format("rows: {}, cols: {}\n", rows, cols);
            for (std::size_t r = 0; r < rows; ++r)
            {
                for (std::size_t c = 0; c < cols; ++c)
                {
                    std::cout << all_mat_view[mat_idx, r, c] << " ";
                }
                std::cout << "\n";
            }
        }

        std::cout.flush();
    }
    catch (std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        std::exit(1);
    }
    return 0;
}