#ifndef GF_VAR_HPP
#define GF_VAR_HPP

#include <cstdint>
#include <array>

class GF_var
{
public:
    constexpr GF_var() noexcept: value{0}
    {

    }

    constexpr GF_var(uint8_t value) noexcept: value{value}
    {

    }

    constexpr operator uint32_t() const noexcept
    {
        return static_cast<uint8_t>(value);
    }

    constexpr GF_var operator+(GF_var other) const noexcept
    {
        return this->value ^ other.value;
    }
    constexpr GF_var operator-(GF_var other) const noexcept
    {
        return this->value ^ other.value;
    }

    constexpr GF_var & operator+=(GF_var other) noexcept
    {
        this->value = (this->value ^ other.value);

        return *this;
    }
    constexpr GF_var & operator-=(GF_var other) noexcept
    {
        this->value = (this->value ^ other.value);

        return *this;
    }

    constexpr GF_var operator*(GF_var other) const noexcept
    {
        if(this->value == 0 || other.value == 0)
        {
            return 0;
        }

        uint16_t a = log[this->value];

        a += log[other.value];
        a %= 255;

        return antilog[a];
    }
    constexpr GF_var operator/(GF_var other) const noexcept
    {
        if(this->value == 0 || other.value == 0)
        {
            return 0;
        }

        uint16_t a = log[this->value] + 255;

        a -= log[other.value];
        a %= 255;

        return antilog[a];
    }

    constexpr GF_var & operator*=(GF_var other) noexcept
    {
        if(this->value == 0 || other.value == 0)
        {
            this->value = 0;
            return *this;
        }

        uint16_t a = log[this->value];

        a += log[other.value];
        a %= 255;

        this->value = antilog[a];

        return *this;
    }
    constexpr GF_var & operator/=(GF_var other) noexcept
    {
        if(this->value == 0 || other.value == 0)
        {
            return *this;
        }

        uint16_t a = log[this->value] + 255;

        a -= log[other.value];
        a %= 255;

        this->value = antilog[a];

        return *this;
    }

    static const std::array<uint16_t, 256> log;
    static const std::array<uint16_t, 256> antilog;

private:
    static constexpr std::array<std::array<uint16_t, 256>, 2> Init_logs() noexcept
    {
        std::array<std::array<uint16_t, 256>, 2> result{};

        uint16_t a{1};
        for(uint32_t i{0}; i < 255; i++, a = (a << 1))
        {
            if(a > 255)
            {
                a = (a ^ mod);
            }

            result[0][a] = i;
            result[1][i] = a;
        }

        return result;
    }

    uint16_t value{};

    static constexpr uint16_t mod{285};
};

inline constexpr std::array<uint16_t, 256> GF_var::log = GF_var::Init_logs()[0];
inline constexpr std::array<uint16_t, 256> GF_var::antilog = GF_var::Init_logs()[1];

#endif // GF_VAR_HPP
