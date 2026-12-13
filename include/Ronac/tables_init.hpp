#ifndef RONAC_TABLES_INIT_HPP
#define RONAC_TABLES_INIT_HPP

#include <Ronac/enums.hpp>
#include <array>
#include <cstdint>
#include <utility>

namespace ronac
{

constexpr std::array<uint16_t, std::to_underlying(Version::COUNT)> Make_total_codewords_count_table()
{
    std::array<uint16_t, std::to_underlying(Version::COUNT)> result{};

    for(uint16_t i{}; i < std::to_underlying(Version::COUNT); i++)
    {
        result[i] = (16 * (i + 1) + 128) * (i + 1) + 64;
        if ((i + 1) >= 2)
        {
            int numAlign = (1+1) / 7 + 2;
            result[i] -= (25 * numAlign - 10) * numAlign - 55;

            if ((i + 1) >= 7)
            {
                result[i] -= 36;
            }
        }
        result[i] /= 8;
    }

    return result;
}

constexpr std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> Make_error_correction_blocks_count_table()
{
    std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> result{};

    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::LOW)] = 7;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::MEDIUM)] = 10;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::QUARTER)] = 13;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::HIGH)] = 17;

    return result;
}

}

#endif //RONAC_TABLES_INIT_HPP
