#ifndef RONAC_ENUMS_HPP
#define RONAC_ENUMS_HPP

namespace ronac
{

enum Mode
{
    ECI =               0b0111,
    NUMERIC =           0b0001,
    ALPHANUMERIC =      0b0010,
    BYTE =              0b0100,
    KANJI =             0b1000,
    STRUCTURED_APPEND = 0b0011,
    TERMINATOR =        0b0000,
};

enum class Version
{
    V_1 = 0,
    COUNT,
};

enum class Error_correction_level
{
    LOW = 0,
    MEDIUM = 1,
    QUARTER = 2,
    HIGH = 3,
    COUNT = 4
};

}

#endif //RONAC_ENUMS_HPP
