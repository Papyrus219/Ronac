#include <Ronac/qr_generator.hpp>
#include <Ronac/g_genetator.hpp>
#include <iostream>
#include <bitset>
#include <cassert>
#include <string>

using namespace ronac;

std::vector<std::vector<bool>> ronac::Qr_generator::Generate_qr_code(const std::string & message, Error_correction_level error_correction_level)
{
    this->error_correction_level = error_correction_level;

    auto bytes = Convert_message_into_bytes(message);
    Select_version(bytes);
    Add_padding_bytes(bytes);

    auto format_information = Make_format_information();

    code.clear();
    code.resize( 21 + (std::to_underlying(version) * 4), std::vector<bool>(21 + (std::to_underlying(version) * 4), false) );

    is_inmutable.clear();
    is_inmutable.resize( 21 + (std::to_underlying(version) * 4), std::vector<bool>(21 + (std::to_underlying(version) * 4), false) );

    Place_finder_patterns_on_matrix();
    Place_alignment_patterns_on_matrix();
    Place_timing_pattern_on_matrix();
    Place_most_important_bit_on_matrix();
    Place_format_information_on_matrix(format_information);

    Place_bytes_on_matrix(bytes);
    Xor_matrix_with_mask();

    return code;
}

std::vector<uint8_t> ronac::Qr_generator::Convert_message_into_bytes(const std::string & message)
{
    std::vector<uint8_t> bytes_tmp{}, bytes{};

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
    }

    return bytes;
}

void ronac::Qr_generator::Select_version(const std::vector<uint8_t> & bytes)
{
    for(uint8_t ver{}; ver < std::to_underlying(Version::COUNT); ver++)
    {
        if((total_codewords_count_table[ver] - error_correction_codewords_count_table[ver][ std::to_underlying(error_correction_level) ]) >= bytes.size() )
        {
            std::clog << "Version: " << static_cast<uint32_t>(ver) << '\n';

            version = Version{ver};
            return;
        }
    }
}

void ronac::Qr_generator::Add_padding_bytes(std::vector<uint8_t> & bytes)
{
    uint16_t data_blocks_amount = total_codewords_count_table[std::to_underlying(version)] - error_correction_codewords_count_table[std::to_underlying(version)][std::to_underlying(error_correction_level)];

    bytes.reserve(data_blocks_amount + 1);

    bool fill_mode{true};
    for(std::size_t i{bytes.size()}; i < data_blocks_amount; i++)
    {
        bytes.push_back( (fill_mode)? 0b11101100 : 0b00010001 );

        fill_mode = !fill_mode;
    }
}


std::vector<uint8_t> ronac::Qr_generator::Make_error_correction_codes(const std::vector<uint8_t> & bytes)
{
    uint16_t error_codes_amount = error_correction_codewords_count_table[std::to_underlying(version)][std::to_underlying(error_correction_level)] / error_correction_blocks_count_table[std::to_underlying(version)][std::to_underlying(error_correction_level)];
    uint16_t data_blocks_amount = bytes.size();

    auto g = G_generator::Generate_G(error_codes_amount);

    std::vector<GF_var> buf{};
    buf.reserve(data_blocks_amount + error_codes_amount);

    assert(bytes.size() == data_blocks_amount);

    for(uint16_t i{}; i < bytes.size(); i++)
    {
        buf.push_back( bytes[i] );
    }

    for(uint16_t i{}; i < error_codes_amount; i++)
    {
        buf.push_back( 0 );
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

    std::vector<uint8_t> result{};
    for(uint16_t i{data_blocks_amount}; i < data_blocks_amount + error_codes_amount; i++)
    {
        result.push_back( buf[i] );
    }

    return result;
}

std::bitset<15> ronac::Qr_generator::Make_format_information()
{
    std::bitset<15> format_information{};

    std::bitset<2> error_correcton_level = std::to_underlying(error_correction_level);
    std::bitset<3> mask_type = std::to_underlying(this->mask_type);

    for(uint32_t i{13}; i <= 14; i++)
    {
        format_information[i] = error_correcton_level[i - 13 ];
    }
    for(uint32_t i{10}; i <= 12; i++)
    {
        format_information[i] = mask_type[i - 10];
    }

    uint16_t value = format_information.to_ulong();

    while(std::bit_width(value) > 10)
    {

        value ^=  (format_information_xor_number_1 << (std::bit_width(value) - 11));
    }

    std::bitset<10> error_correction_codes{value};

    for(uint32_t i{}; i < 10; i++)
    {
        format_information[i] = error_correction_codes[i];
    }

    format_information ^= format_information_xor_number_2;

    return format_information;
}

void ronac::Qr_generator::Place_finder_patterns_on_matrix()
{
    auto code_size = code.size();

    for(std::size_t i{0}; i < 7; i++)
    {
        for(std::size_t j{0}; j < 7; j++)
        {
            is_inmutable[i][j] = true;

            if(i == 1 && (j > 0 && j < 6)) continue;
            if(i == 5 && (j > 0 && j < 6)) continue;
            if(j == 1 && (i > 0 && i < 6)) continue;
            if(j == 5 && (i > 0 && i < 6)) continue;

            code[i][j] = true;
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
            is_inmutable[i][j] = true;

            if(i == 1 && (j > code_size - 7 && j < code_size - 1)) continue;
            if(i == 5 && (j > code_size - 7 && j < code_size - 1)) continue;
            if(j == code_size - 6 && (i > 0 && i < 6)) continue;
            if(j == code_size - 2 && (i > 0 && i < 6)) continue;

            code[i][j] = true;
        }
    }

    for(std::size_t i{}; i <= 7; i++)
    {
        is_inmutable[7][code_size - (8-i)] = true;
        is_inmutable[i][code_size - 8] = true;
    }

    for(std::size_t i{code_size - 7}; i < code_size; i++)
    {
        for(std::size_t j{0}; j < 7; j++)
        {
            is_inmutable[i][j] = true;

            if(i == code_size - 6 && (j > 0 && j < 6)) continue;
            if(i == code_size - 2 && (j > 0 && j < 6)) continue;
            if(j == 1 && (i > code_size - 7 && i < code_size - 1)) continue;
            if(j == 5 && (i > code_size - 7 && i < code_size - 1)) continue;

            code[i][j] = true;
        }
    }

    for(std::size_t i{}; i <= 7; i++)
    {
        is_inmutable[code_size - 8][i] = true;
        is_inmutable[code_size - (8-i)][7] = true;
    }
}

void ronac::Qr_generator::Place_timing_pattern_on_matrix()
{
    auto code_size = code.size();

    for(std::size_t i{6}; i < code_size; i++)
    {
        if(i % 2 == 0)
        {
            code[i][6] = true;
        }

        is_inmutable[i][6] = true;
    }

    for(std::size_t j{6}; j < code_size; j ++)
    {
        if(j % 2 == 0)
        {
            code[6][j] = true;
        }

        is_inmutable[6][j] = true;
    }
}

void ronac::Qr_generator::Place_alignment_patterns_on_matrix()
{
    auto info = align_patterns_info_table[std::to_underlying(version)];

    for(uint32_t i{}; i < info.patterns_coordinates_amount; i++)
    {
        for(uint32_t j{}; j < info.patterns_coordinates_amount; j++)
        {
            if(!is_inmutable[info.pattern_coordinates[i]][info.pattern_coordinates[j]])
            {
                auto center_y = info.pattern_coordinates[i];
                auto center_x = info.pattern_coordinates[j];

                code[center_y][center_x] = true;

                for(uint32_t y{center_y - 2}; y <= center_y + 2; y++)
                {
                    code[y][center_x - 2] = true;
                    code[y][center_x + 2] = true;
                }
                for(uint32_t x{center_x - 2}; x <= center_x + 2; x++)
                {
                    code[center_y - 2][x] = true;
                    code[center_y + 2][x] = true;
                }

                for(uint32_t y{center_y - 2}; y <= center_y + 2; y++)
                {
                    for(uint32_t x{center_x - 2}; x <= center_x + 2; x++)
                    {
                        is_inmutable[y][x] = true;
                    }
                }
            }
        }
    }

}

void ronac::Qr_generator::Place_most_important_bit_on_matrix()
{
    code[4 * (std::to_underlying(version) + 1) + 9][8] = true;
    is_inmutable[4 * (std::to_underlying(version) + 1) + 9][8] = true;
}

void ronac::Qr_generator::Place_format_information_on_matrix(const std::bitset<15> & format_information)
{
    auto code_size = code.size();

    for(uint16_t i{}; i <= 5; i++)
    {
        code[i][8] = format_information[i];

        is_inmutable[i][8] = true;
    }
    for(uint16_t i{7}; i <= 8; i++)
    {
        code[i][8] = format_information[i - 1];

        is_inmutable[i][8] = true;
    }

    for(uint16_t i{}; i < 2; i++)
    {
        code[8][8 - i] = format_information[7 + i];

        is_inmutable[8][8 - i] = true;
    }
    for(uint16_t i{3}; i <= 8; i++)
    {
        code[8][8 - i] = format_information[7 + i - 1];

        is_inmutable[8][8 - i] = true;
    }

    for(uint16_t i{}; i < 8; i++)
    {
        code[8][code_size - 1 - i] = format_information[i];
        is_inmutable[8][code_size - 1 - i] = true;
    }
    for(uint16_t i{}; i < 7; i++)
    {
        code[code_size - 1 - i][8] = format_information[14 - i];
        is_inmutable[code_size - 1 - i][8] = true;
    }
}

void ronac::Qr_generator::Place_bytes_on_matrix(const std::vector<uint8_t> & bytes)
{
    uint32_t blocks_amount = error_correction_blocks_count_table[std::to_underlying(version)][std::to_underlying(error_correction_level)];

    uint32_t error_code_words_amount = error_correction_codewords_count_table[std::to_underlying(version)][std::to_underlying(error_correction_level)];

    uint32_t data_words_amount = total_codewords_count_table[std::to_underlying(version)] - error_code_words_amount;

    std::vector<std::vector<uint8_t>> data_blocks{};
    std::vector<std::vector<uint8_t>> error_correction_blocks{};

    data_blocks.resize(blocks_amount);
    error_correction_blocks.resize(blocks_amount);

    uint32_t data_words_for_block = data_words_amount / blocks_amount;
    int32_t data_words_left = data_words_amount - (data_words_for_block * blocks_amount);
    uint32_t next_word_id{};

    for(uint32_t i{}; i < blocks_amount; i++)
    {
        data_blocks[i].resize(data_words_for_block);
    }

    for(int32_t i{data_words_left - 1}; i >= 0; i--)
    {
        data_blocks[blocks_amount - i - 1].resize(data_words_for_block + 1);
    }


    for(uint32_t i{}; i < blocks_amount; i++)
    {
        for(uint32_t j{}; j < data_blocks[i].size(); j++)
        {
            data_blocks[i][j] = bytes[next_word_id];
            next_word_id++;
        }
    }

    for(uint32_t i{}; i < blocks_amount; i++)
    {
        error_correction_blocks[i] = Make_error_correction_codes(data_blocks[i]);
    }

    std::clog << "Blocks amount: " << blocks_amount << '\n';
    for(uint32_t i{}; i < blocks_amount; i++)
    {
        std::clog << "Block " << i << ": " << data_blocks[i].size() << '\n';
    }

    std::clog << "Error blocks amount: " << blocks_amount << '\n';
    for(uint32_t i{}; i < blocks_amount; i++)
    {
        std::clog << "Block " << i << ": " << error_correction_blocks[i].size() << '\n';
    }

    enum Direction
    {
        UP,
        DOWN,
    } current_direction{UP};

    enum Side
    {
        LEFT,
        RIGHT
    } current_side{RIGHT};

    int32_t matrix_size = code.size();
    int32_t right_y{matrix_size}, right_x{ matrix_size + 1 };

    uint32_t byte_index{}, word_count{};
    uint32_t block_id = 0;
    current_side = RIGHT;
    while(word_count < data_words_amount)
    {
        std::bitset<8> word =  data_blocks[block_id][byte_index];

        int32_t bit_index{word.size() - 1};
        while(bit_index >= 0)
        {
            if(right_y >= matrix_size)
            {
                current_direction = UP;
                right_y--;
                right_x -= 2;

                if(right_x == 6)
                {
                    right_x--;
                }
            }

            if(right_y < 0)
            {
                current_direction = DOWN;
                right_y++;
                right_x -= 2;

                if(right_x == 6)
                {
                    right_x--;
                }
            }

            if(current_side == LEFT)
            {
                if(!is_inmutable[right_y][right_x - 1])
                {
                    code[right_y][right_x-1] = word[bit_index];
                    bit_index--;
                }

                (current_direction == UP)? right_y-- : right_y++;
                current_side = RIGHT;
            }
            else
            {

                if(!is_inmutable[right_y][right_x])
                {
                    code[right_y][right_x] = word[bit_index];
                    bit_index--;
                }

                current_side = LEFT;
            }
        }

        word_count++;
        block_id++;
        if(block_id == blocks_amount)
        {
            byte_index++;
            block_id = 0;

            while(block_id < blocks_amount && data_blocks[block_id].size() <= byte_index)
            {
                block_id++;
            }
        }
    }

    byte_index = 0;
    word_count = 0;
    block_id = 0;
    while(word_count < error_code_words_amount)
    {
        std::bitset<8> word =  error_correction_blocks[block_id][byte_index];

        int32_t bit_index{word.size() - 1};
        while(bit_index >= 0)
        {
            if(right_y >= matrix_size)
            {
                current_direction = UP;
                right_y--;
                right_x -= 2;

                if(right_x == 6)
                {
                    right_x--;
                }
            }

            if(right_y < 0)
            {
                current_direction = DOWN;
                right_y++;
                right_x -= 2;

                if(right_x == 6)
                {
                    right_x--;
                }
            }

            if(current_side == LEFT)
            {
                if(!is_inmutable[right_y][right_x - 1])
                {
                    code[right_y][right_x-1] = word[bit_index];
                    bit_index--;
                }

                (current_direction == UP)? right_y-- : right_y++;
                current_side = RIGHT;
            }
            else
            {

                if(!is_inmutable[right_y][right_x])
                {
                    code[right_y][right_x] = word[bit_index];
                    bit_index--;
                }

                current_side = LEFT;
            }
        }

        word_count++;
        block_id++;
        if(block_id == blocks_amount)
        {
            byte_index++;
            block_id = 0;
        }
    }
}

void ronac::Qr_generator::Xor_matrix_with_mask()
{
    auto code_size = code.size();
    auto condiction = Get_xor_condiction_for_mask_type(mask_type);

    for(uint32_t i{}; i < code_size; i++)
    {
        for(uint32_t j{}; j < code_size; j++)
        {
            if(is_inmutable[i][j])
            {
                continue;
            }

            code[i][j] = code[i][j] ^ ( (condiction(i, j))? 1 : 0);
        }
    }
}

std::function<bool(int i, int j)> ronac::Qr_generator::Get_xor_condiction_for_mask_type(Mask_type mask_type)
{
    switch(mask_type)
    {
        case Mask_type::FRED:
                return [](int i, int j){return (i + j) % 2 == 0;};
        case Mask_type::ROWS:
                return [](int i, int j){return i % 2 == 0;};
        case Mask_type::COULMNS:
                return [](int i, int j){return j % 3 == 0;};
        case Mask_type::DIAGONAL:
                return [](int i, int j){return (i + j) % 3 == 0;};
        case Mask_type::CHESS:
            return [](int i, int j){return ( (i / 2) + (j / 3) ) % 2 == 0;};
        case Mask_type::CROSSES:
            return [](int i, int j){return ( ((i * j) % 2) + ((i * j) % 3) ) == 0;};
        case Mask_type::EYES:
            return [](int i, int j){return (((i * j) % 2) + ((i * j) % 3)) % 2 == 0;};
        case Mask_type::PUZZLES:
            return [](int i, int j){return (((i + j) % 2) + ((i * j) % 3)) % 2 == 0;};
    }

    return [](int i, int j){return true;};
}





