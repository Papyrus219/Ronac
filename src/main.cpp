#include <iostream>
#include <array>
#include <cstdint>
#include "./g_genetator.hpp"
#include "./gf_var.hpp"

using Qr_code = std::array<std::array<bool, 21>, 21>;

void Setup(Qr_code & code);
void Add_finder_patterns(Qr_code & code);
void Add_timing_pattern(Qr_code & code);
void Print_code(const Qr_code & code);

int main(int argc, char **argv)
{
    Qr_code qr_code{};

    std::vector<GF_var> buf{};
    constexpr auto g_10 = G_generator::Generate_G<10>();

    uint16_t x{};
    for(uint32_t i{}; i < 26; i++)
    {
        std::cin >> x;
        buf.push_back(x);
    }

    for(uint32_t step{}; step < 16; step++)
    {
        auto lead = buf[step];
        if(lead == 0)
        {
            continue;
        }

        for(uint32_t i{}; i < 11; i++)
        {
            GF_var iloczyn = (g_10[i] * lead);

            buf[step + i] = (buf[step + i] + iloczyn);
        }
    }

    std::vector<GF_var> result{};
    for(std::size_t i{buf.size() - 10}; i < buf.size(); i++)
    {
        result.push_back(buf[i]);
    }

    Setup(qr_code);
    Add_finder_patterns(qr_code);
    Add_timing_pattern(qr_code);

    Print_code(qr_code);

    std::cout << "Result: ";
    for(auto x : result)
    {
        std::cout << static_cast<uint32_t>(x) << " ";
    }
    std::cout << '\n';

    return 0;
}

void Setup(Qr_code & code)
{
    for(uint32_t i{}; i < code.size(); i++)
    {
        for(uint32_t j{}; j < code[0].size(); j++)
        {
            code[i][j] = false;
        }
    }
}

void Add_finder_patterns(Qr_code & code)
{
    for(uint32_t i{0}; i <= 6; i++)
    {
        for(uint32_t j{0}; j <= 6; j++)
        {
            if(i == 1 && (j > 0 && j < 6)) continue;
            if(i == 5 && (j > 0 && j < 6)) continue;
            if(j == 1 && (i > 0 && i < 6)) continue;
            if(j == 5 && (i > 0 && i < 6)) continue;

            code[i][j] = true;
        }
    }

    for(uint32_t i{0}; i <= 6; i++)
    {
        for(uint32_t j{14}; j <= 20; j++)
        {
            if(i == 1 && (j > 14 && j < 20)) continue;
            if(i == 5 && (j > 14 && j < 20)) continue;
            if(j == 15 && (i > 0 && i < 6)) continue;
            if(j == 19 && (i > 0 && i < 6)) continue;

            code[i][j] = true;
        }
    }

    for(uint32_t i{14}; i <= 20; i++)
    {
        for(uint32_t j{0}; j <= 6; j++)
        {
            if(i == 15 && (j > 0 && j < 6)) continue;
            if(i == 19 && (j > 0 && j < 6)) continue;
            if(j == 1 && (i > 14 && i < 20)) continue;
            if(j == 5 && (i > 14 && i < 20)) continue;

            code[i][j] = true;
        }
    }
}

void Add_timing_pattern(Qr_code & code)
{
    for(uint32_t i{6}; i < code.size(); i += 2)
    {
        code[i][6] = true;
    }

    for(uint32_t j{6}; j < code[0].size(); j += 2)
    {
        code[6][j] = true;
    }
}

void Print_code(const Qr_code & code)
{
    const char * black = "\033[40m  \033[0m";
    const char * white = "\033[47m  \033[0m";


    for(uint32_t i{}; i < 4; i++)
    {
        for(uint32_t j{}; j < code[0].size() + 8; j++)
        {
            std::cout << white;
        }
        std::cout << '\n';
    }

    for(uint32_t i{}; i < code.size(); i++)
    {
        for(uint32_t j{}; j < 4; j++)
        {
            std::cout << white;
        }

        for(uint32_t j{}; j < code[0].size(); j++)
        {
            std::cout << ( (code[i][j])? black : white );
        }

        for(uint32_t j{}; j < 4; j++)
        {
            std::cout << white;
        }
        std::cout << '\n';
    }

    for(uint32_t i{}; i < 4; i++)
    {
        for(uint32_t j{}; j < code[0].size() + 8; j++)
        {
            std::cout << white;
        }
        std::cout << '\n';
    }
}
