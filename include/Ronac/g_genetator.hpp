#ifndef G_GENERATOR_HPP
#define G_GENERATOR_HPP

#include <vector>
#include "./gf_var.hpp"

class G_generator
{
public:
    template<uint32_t N>
    static constexpr std::array<GF_var, N + 1> Generate_G() noexcept
    {
        std::array<GF_var, N + 1> result{};
        result[0] = 1;

        GF_var alpha_pow{1};
        const GF_var alpha{2};

        for(uint32_t i{}; i < N; i++)
        {
            for(uint32_t j{i + 1}; j > 0; j--)
            {
                result[j] = result[j] + (result[j - 1] * alpha_pow);
            }
            alpha_pow *= alpha;
        }

        return result;
    }

    static std::vector<GF_var> Generate_G(uint32_t n)
    {
        std::vector<GF_var> result(n + 1, 0);
        result[0] = 1;

        GF_var alpha_pow{1};
        const GF_var alpha{2};

        for(uint32_t i{}; i < n; i++)
        {
            for(uint32_t j{i + 1}; j > 0; j--)
            {
                result[j] = result[j] + (result[j - 1] * alpha_pow);
            }
            alpha_pow *= alpha;
        }

        return result;
    }
};

#endif //G_GENERATOR_HPP
