#include <Ronac/qr_generator.hpp>
#include <Ronac/g_genetator.hpp>
#include <iostream>
#include <bitset>

using namespace ronac;

std::vector<std::vector<bool>> ronac::Qr_generator::Generate_qr_code(const std::string & message, Error_correction_level error_correction_level)
{
    this->error_correction_level = error_correction_level;

    auto bytes = Convert_message(message);

    Select_version(bytes);
    Add_error_correction_codes(bytes);

    code.clear();
    code.resize( 21 + (std::to_underlying(version) * 4), std::vector<bool>(21 + (std::to_underlying(version) * 4), false) );

    is_inmutable.clear();
    is_inmutable.resize( 21 + (std::to_underlying(version) * 4), std::vector<bool>(21 + (std::to_underlying(version) * 4), false) );

    Add_finder_patterns();
    Add_timing_pattern();

    return code;
}

std::vector<uint8_t> ronac::Qr_generator::Convert_message(const std::string & message)
{
    uint16_t data_blocks_amount = total_codewords_count_table[std::to_underlying(version)] - error_correction_blocks_count_table[std::to_underlying(version)][std::to_underlying(error_correction_level)];

    std::vector<uint8_t> bytes_tmp{}, bytes{};
    bytes_tmp.reserve(data_blocks_amount + 1);

    Mode mode{BYTE};
    bytes_tmp.push_back(mode);
    bytes_tmp.push_back(message.size());

    for(auto c : message)
    {
        bytes_tmp.push_back(c);
    }

    bytes_tmp.push_back( Mode::TERMINATOR );

    constexpr uint8_t high{0b11110000};
    constexpr uint8_t low{0b00001111};

    for(std::size_t i{1}; i < bytes_tmp.size(); i++)
    {
        uint8_t byte{};

        byte |= ((bytes_tmp[i-1] & low) << 4);
        byte |= ((bytes_tmp[i] & high) >> 4);

        bytes.push_back( byte );
        std::clog << static_cast<uint32_t>(byte) << " ";
    }

    std::clog << '\n' << bytes.size() << "\n";

    bool fill_mode{true};
    for(std::size_t i{bytes.size()}; i < data_blocks_amount; i++)
    {
        bytes.push_back( (fill_mode)? 0b11101100 : 0b00010001 );
    }
    ///@todo Too big size. Fix this moron!
    std::clog << "\nSize: " << bytes.size() << '\n';

    return bytes;
}

void ronac::Qr_generator::Select_version(const std::vector<uint8_t> & bytes)
{
    for(uint16_t ver{}; ver < std::to_underlying(Version::COUNT); ver++)
    {
        if((total_codewords_count_table[ver] - error_correction_blocks_count_table[ver][ std::to_underlying(error_correction_level) ]) >= bytes.size() )
        {
            version = Version{ver};
            return;
        }
    }
}

void ronac::Qr_generator::Add_error_correction_codes(std::vector<uint8_t> & bytes)
{
    uint16_t error_codes_amount = error_correction_blocks_count_table[std::to_underlying(version)][std::to_underlying(error_correction_level)];
    uint16_t data_blocks_amount = total_codewords_count_table[std::to_underlying(version)] - error_codes_amount;

    auto g = G_generator::Generate_G(error_codes_amount);

    std::vector<GF_var> buf{};
    buf.reserve(data_blocks_amount + error_codes_amount);
    bytes.reserve(data_blocks_amount + error_codes_amount);

    for(uint16_t i{}; i < error_codes_amount; i++)
    {
        bytes.push_back( 0 );
    }

    for(uint16_t i{}; i < bytes.size(); i++)
    {
        buf.push_back( bytes[i] );
    }

    for(uint32_t step{}; step < data_blocks_amount; step++)
    {
        auto lead = buf[step];
        if(lead == 0)
        {
            continue;
        }

        for(uint32_t i{}; i <= error_codes_amount; i++)
        {
            GF_var product = (g[i] * lead);

            buf[step + i] = (buf[step + i] + product);
        }
    }

    for(uint16_t i{data_blocks_amount}; i < data_blocks_amount + error_codes_amount; i++)
    {
        bytes[i] = buf[i];
    }

    std::clog << '\n';
    for(uint16_t i{}; i < bytes.size(); i++)
    {
        std::clog << static_cast<uint32_t>(bytes[i]) << " ";
    }
    std::clog << '\n';
}

void ronac::Qr_generator::Add_finder_patterns()
{
    auto code_size = code.size();

    for(std::size_t i{0}; i < 7; i++)
    {
        for(std::size_t j{0}; j < 7; j++)
        {
            if(i == 1 && (j > 0 && j < 6)) continue;
            if(i == 5 && (j > 0 && j < 6)) continue;
            if(j == 1 && (i > 0 && i < 6)) continue;
            if(j == 5 && (i > 0 && i < 6)) continue;

            code[i][j] = true;
            is_inmutable[i][j] = true;
        }
    }

    for(std::size_t i{}; i <= 7; i++)
    {
        is_inmutable[7][i] = true;
        is_inmutable[i][7] = true;
    }

    for(std::size_t i{0}; i < 7; i++)
    {
        for(std::size_t j{code_size - 7}; j < code_size; j++)
        {
            if(i == 1 && (j > code_size - 7 && j < code_size - 1)) continue;
            if(i == 5 && (j > code_size - 7 && j < code_size - 1)) continue;
            if(j == code_size - 6 && (i > 0 && i < 6)) continue;
            if(j == code_size - 2 && (i > 0 && i < 6)) continue;

            code[i][j] = true;
            is_inmutable[i][j] = true;
        }
    }

    for(std::size_t i{}; i <= 7; i++)
    {
        is_inmutable[code_size - (8-i)][i] = true;
        is_inmutable[i][code_size - 8] = true;
    }

    for(std::size_t i{code_size - 7}; i < code_size; i++)
    {
        for(std::size_t j{0}; j < 7; j++)
        {
            if(i == code_size - 6 && (j > 0 && j < 6)) continue;
            if(i == code_size - 2 && (j > 0 && j < 6)) continue;
            if(j == 1 && (i > code_size - 7 && i < code_size - 1)) continue;
            if(j == 5 && (i > code_size - 7 && i < code_size - 1)) continue;

            code[i][j] = true;
            is_inmutable[i][j] = true;
        }
    }

    for(std::size_t i{}; i <= 7; i++)
    {
        is_inmutable[code_size - 8][i] = true;
        is_inmutable[i][code_size - (8-i)] = true;
    }
}

void ronac::Qr_generator::Add_timing_pattern()
{
    auto code_size = code.size();

    for(std::size_t i{6}; i < code_size; i += 2)
    {
        code[i][6] = true;
        is_inmutable[i][6] = true;
    }

    for(std::size_t j{6}; j < code_size; j += 2)
    {
        code[6][j] = true;
        is_inmutable[6][j] = true;
    }
}
