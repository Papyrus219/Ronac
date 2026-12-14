#ifndef RONAC_ALIGN_PATTERN_INFO_HPP
#define RONAC_ALIGN_PATTERN_INFO_HPP

#include <array>
#include <cstdint>

namespace ronac
{

struct Align_pattern_info
{
    uint32_t patterns_amount{};
    uint32_t patterns_coordinates_amount{};
    std::array<uint32_t, 7> pattern_coordinates{};
};


}

#endif //RONAC_ALIGN_PATTERN_INFO_HPP
