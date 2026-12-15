#ifndef RONAC_QR_GENERATOR_HPP
#define RONAC_QR_GENERATOR_HPP

#include <Ronac/enums.hpp>
#include <Ronac/tables_init.hpp>
#include <vector>
#include <array>
#include <string>
#include <cstdint>
#include <utility>
#include <bitset>
#include <functional>

namespace ronac
{

class Qr_generator
{
public:
    std::vector<std::vector<bool>> Generate_qr_code(const std::string & message, Error_correction_level error_correction_level);

private:
    std::vector<uint8_t> Convert_message_into_bytes(const std::string & message);

    void Select_version(const std::vector<uint8_t> & bytes);

    void Add_padding_bytes(std::vector<uint8_t> & bytes);

    std::vector<uint8_t> Make_error_correction_codes(const std::vector<uint8_t> & bytes);
    std::bitset<15> Make_format_information();

    void Place_finder_patterns_on_matrix();
    void Place_timing_pattern_on_matrix();
    void Place_alignment_patterns_on_matrix();
    void Place_most_important_bit_on_matrix();
    void Place_format_information_on_matrix(const std::bitset<15> & format_information);

    void Place_bytes_on_matrix(const std::vector<uint8_t> & bytes);

    void Xor_matrix_with_mask();

    Version version{Version::V_1};
    Error_correction_level error_correction_level{};
    Mask_type mask_type{Mask_type::PUZZLES};

    std::function<bool(int i, int j)> Get_xor_condiction_for_mask_type(Mask_type mask_type);

    std::vector<std::vector<bool>> code{};
    std::vector<std::vector<bool>> is_inmutable{};

    static constexpr uint32_t format_information_xor_number_1 = 0b10100110111;
    static constexpr uint32_t format_information_xor_number_2 = 0b101010000010010;

    static constexpr std::array<uint16_t, std::to_underlying(Version::COUNT)> total_codewords_count_table = Make_total_codewords_count_table();

    static constexpr std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> error_correction_codewords_count_table = Make_error_correction_codewords_count_table();

    static constexpr std::array<std::array<uint16_t, std::to_underlying(Error_correction_level::COUNT)>, std::to_underlying(Version::COUNT)> error_correction_blocks_count_table = Make_error_correction_blocks_count_table();

    static constexpr std::array<Align_pattern_info, std::to_underlying(Version::COUNT)> align_patterns_info_table = Make_align_patterns_info_table();
};

}

#endif // RONAC_QR_GENERATOR_HPP
