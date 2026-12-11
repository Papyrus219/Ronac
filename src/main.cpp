#include <iostream>
#include <array>
#include <cstdint>
#include <Ronac/qr_generator.hpp>

int main(int argc, char **argv)
{
/*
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
    std::cout << "Result: ";
    for(auto x : result)
    {
         std::cout << static_cast<uint32_t>(x) << " ";
    }
    std::cout << '\n';
    */

    ronac::Qr_generator generator{};
    auto code = generator.Generate_qr_code("Siema Eniu!", ronac::Error_correction_level::MEDIUM);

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

    return 0;
}

