#ifndef RONAC_ENUMS_HPP
#define RONAC_ENUMS_HPP

#include <cstdint>

namespace ronac
{

enum Mode: uint8_t
{
    ECI =               0b0111,
    NUMERIC =           0b0001,
    ALPHANUMERIC =      0b0010,
    BYTE =              0b0100,
    KANJI =             0b1000,
    STRUCTURED_APPEND = 0b0011,
    TERMINATOR =        0b0000,
};

enum class Version: uint8_t
{
    V_1 = 0,
    V_2 = 1,
    V_3 = 2,
    V_4 = 3,
    V_5 = 4,
    V_6 = 5,
    COUNT,
};

enum class Error_correction_level: uint8_t
{
    LOW      = 0b001,
    MEDIUM   = 0b000,
    QUARTER  = 0b011,
    HIGH     = 0b010,
    COUNT    = 0b100
};

enum class Mask_type: uint8_t
{
    FRED     = 0b000,
    ROWS     = 0b001,
    COULMNS  = 0b010,
    DIAGONAL = 0b011,
    CHESS    = 0b100,
    CROSSES  = 0b101,
    EYES     = 0b110,
    PUZZLES  = 0b111


};

}

#endif //RONAC_ENUMS_HPP
