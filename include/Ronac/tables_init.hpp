#ifndef RONAC_TABLES_INIT_HPP
#define RONAC_TABLES_INIT_HPP

#include <Ronac/enums.hpp>
#include <Ronac/align_pattern_info.hpp>
#include <array>
#include <cstdint>
#include <utility>

namespace ronac
{

constexpr std::array<uint16_t, std::to_underlying(Version::COUNT)> Make_total_codewords_count_table()
{
    std::array<uint16_t, std::to_underlying(Version::COUNT)> result{};

    result[std::to_underlying(Version::V_1)] = 26;
    result[std::to_underlying(Version::V_2)] = 44;
    result[std::to_underlying(Version::V_3)] = 70;
    result[std::to_underlying(Version::V_4)] = 100;
    result[std::to_underlying(Version::V_5)] = 134;
    result[std::to_underlying(Version::V_6)] = 172;

    return result;
}

constexpr std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> Make_error_correction_codewords_count_table()
{
    std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> result{};

    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::LOW)] = 7;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::MEDIUM)] = 10;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::QUARTER)] = 13;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::HIGH)] = 17;

    result[std::to_underlying(Version::V_2)][std::to_underlying(Error_correction_level::LOW)] = 10;
    result[std::to_underlying(Version::V_2)][std::to_underlying(Error_correction_level::MEDIUM)] = 16;
    result[std::to_underlying(Version::V_2)][std::to_underlying(Error_correction_level::QUARTER)] = 22;
    result[std::to_underlying(Version::V_2)][std::to_underlying(Error_correction_level::HIGH)] = 28;

    result[std::to_underlying(Version::V_3)][std::to_underlying(Error_correction_level::LOW)] = 15;
    result[std::to_underlying(Version::V_3)][std::to_underlying(Error_correction_level::MEDIUM)] = 26;
    result[std::to_underlying(Version::V_3)][std::to_underlying(Error_correction_level::QUARTER)] = 36;
    result[std::to_underlying(Version::V_3)][std::to_underlying(Error_correction_level::HIGH)] = 44;

    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::LOW)] = 20;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::MEDIUM)] = 36;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::QUARTER)] = 52;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::HIGH)] = 64;

    result[std::to_underlying(Version::V_5)][std::to_underlying(Error_correction_level::LOW)] = 26;
    result[std::to_underlying(Version::V_5)][std::to_underlying(Error_correction_level::MEDIUM)] = 48;
    result[std::to_underlying(Version::V_5)][std::to_underlying(Error_correction_level::QUARTER)] = 72;
    result[std::to_underlying(Version::V_5)][std::to_underlying(Error_correction_level::HIGH)] = 88;

    result[std::to_underlying(Version::V_6)][std::to_underlying(Error_correction_level::LOW)] = 36;
    result[std::to_underlying(Version::V_6)][std::to_underlying(Error_correction_level::MEDIUM)] = 64;
    result[std::to_underlying(Version::V_6)][std::to_underlying(Error_correction_level::QUARTER)] = 96;
    result[std::to_underlying(Version::V_6)][std::to_underlying(Error_correction_level::HIGH)] = 112;

    return result;
}

static constexpr std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> Make_error_correction_blocks_count_table()
{
    std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> result{};

    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::LOW)] = 1;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::MEDIUM)] = 1;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::QUARTER)] = 1;
    result[std::to_underlying(Version::V_1)][std::to_underlying(Error_correction_level::HIGH)] = 1;

    result[std::to_underlying(Version::V_2)][std::to_underlying(Error_correction_level::LOW)] = 1;
    result[std::to_underlying(Version::V_2)][std::to_underlying(Error_correction_level::MEDIUM)] = 1;
    result[std::to_underlying(Version::V_2)][std::to_underlying(Error_correction_level::QUARTER)] = 1;
    result[std::to_underlying(Version::V_2)][std::to_underlying(Error_correction_level::HIGH)] = 1;

    result[std::to_underlying(Version::V_3)][std::to_underlying(Error_correction_level::LOW)] = 1;
    result[std::to_underlying(Version::V_3)][std::to_underlying(Error_correction_level::MEDIUM)] = 1;
    result[std::to_underlying(Version::V_3)][std::to_underlying(Error_correction_level::QUARTER)] = 2;
    result[std::to_underlying(Version::V_3)][std::to_underlying(Error_correction_level::HIGH)] = 2;

    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::LOW)] = 1;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::MEDIUM)] = 2;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::QUARTER)] = 2;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::HIGH)] = 4;

    result[std::to_underlying(Version::V_5)][std::to_underlying(Error_correction_level::LOW)] = 1;
    result[std::to_underlying(Version::V_5)][std::to_underlying(Error_correction_level::MEDIUM)] = 2;
    result[std::to_underlying(Version::V_5)][std::to_underlying(Error_correction_level::QUARTER)] = 4;
    result[std::to_underlying(Version::V_5)][std::to_underlying(Error_correction_level::HIGH)] = 4;

    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::LOW)] = 2;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::MEDIUM)] = 4;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::QUARTER)] = 4;
    result[std::to_underlying(Version::V_4)][std::to_underlying(Error_correction_level::HIGH)] = 4;

    return result;
}

constexpr std::array<Align_pattern_info, std::to_underlying(Version::COUNT)> Make_align_patterns_info_table()
{
    std::array<Align_pattern_info, std::to_underlying(Version::COUNT)> result{};

    result[std::to_underlying(Version::V_1)].patterns_amount = 0;
    result[std::to_underlying(Version::V_1)].patterns_coordinates_amount = 0;

    result[std::to_underlying(Version::V_2)].patterns_amount = 1;
    result[std::to_underlying(Version::V_2)].patterns_coordinates_amount = 2;
    result[std::to_underlying(Version::V_2)].pattern_coordinates = {6, 18};

    result[std::to_underlying(Version::V_3)].patterns_amount = 1;
    result[std::to_underlying(Version::V_3)].patterns_coordinates_amount = 2;
    result[std::to_underlying(Version::V_3)].pattern_coordinates = {6, 22};

    result[std::to_underlying(Version::V_4)].patterns_amount = 1;
    result[std::to_underlying(Version::V_4)].patterns_coordinates_amount = 2;
    result[std::to_underlying(Version::V_4)].pattern_coordinates = {6, 26};

    result[std::to_underlying(Version::V_5)].patterns_amount = 1;
    result[std::to_underlying(Version::V_5)].patterns_coordinates_amount = 2;
    result[std::to_underlying(Version::V_5)].pattern_coordinates = {6, 30};

    result[std::to_underlying(Version::V_6)].patterns_amount = 1;
    result[std::to_underlying(Version::V_6)].patterns_coordinates_amount = 2;
    result[std::to_underlying(Version::V_6)].pattern_coordinates = {6, 34};

    return result;
}

}

#endif //RONAC_TABLES_INIT_HPP





























