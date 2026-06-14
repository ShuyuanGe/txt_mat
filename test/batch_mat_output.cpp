#include <random>
#include <iostream>
#include <algorithm>
#include "matrix_output.hpp"

int main(void)
{
    try
    {
        constexpr std::size_t MAT_NUM = 3;

        using MatElem = float;
        constexpr std::size_t ROWS = 3;
        constexpr std::size_t COLS = 4;
        using MatView = std::mdspan<MatElem, std::extents<std::size_t, ROWS, COLS>>;
        constexpr MatElem bnd {2};

        std::vector<MatElem> data_buf (MAT_NUM * ROWS * COLS);
        {
            std::uniform_real_distribution<MatElem> dist {-bnd, bnd};
            std::default_random_engine egn;
            std::generate(data_buf.begin(), data_buf.end(), [&dist, &egn]() -> MatElem{
                return dist(egn);
            });
        }
        
        std::mdspan<MatElem, std::extents<std::size_t, std::dynamic_extent, ROWS, COLS>> all_mat_view {data_buf.data(), MAT_NUM};
        std::vector<char> write_buf {};

        for (std::size_t mat_idx = 0 ; mat_idx < all_mat_view.extent(0) ; ++mat_idx) {
            txt_mat::store_matrix(std::cout, txt_mat::MatShape{ROWS, COLS}, MatView{&all_mat_view[mat_idx,0,0]}, 8, write_buf, ' ', "Test Mat");
            std::cout.flush();
        }

        write_buf.clear();
    }
    catch (std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        std::exit(1);
    }
    return 0;
}