#ifndef RONAC_QR_GENERATOR_HPP
#define RONAC_QR_GENERATOR_HPP

#include <Ronac/enums.hpp>
#include <Ronac/tables_init.hpp>
#include <vector>
#include <array>
#include <string>
#include <cstdint>
#include <utility>

namespace ronac
{

class Qr_generator
{
public:
    std::vector<std::vector<bool>> Generate_qr_code(const std::string & message, Error_correction_level error_correction_level);

private:
    std::vector<uint8_t> Convert_message(const std::string & message);

    void Select_version(const std::vector<uint8_t> & bytes);

    void Add_error_correction_codes(std::vector<uint8_t> & bytes);

    void Add_finder_patterns();
    void Add_timing_pattern();

    Version version{Version::V_1};
    Error_correction_level error_correction_level{};

    std::vector<std::vector<bool>> code{};
    std::vector<std::vector<bool>> is_inmutable{};

    static constexpr std::array<uint16_t, std::to_underlying(Version::COUNT)> total_codewords_count_table = Make_total_codewords_count_table();

    static constexpr std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> error_correction_blocks_count_table = Make_error_correction_blocks_count_table();
};

}

#endif // RONAC_QR_GENERATOR_HPP
