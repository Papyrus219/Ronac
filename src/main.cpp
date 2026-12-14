#include <iostream>
#include <array>
#include <string>
#include <cstring>
#include <cstdint>
#include <Ronac/qr_generator.hpp>

int main(int argc, char **argv)
{
    ronac::Qr_generator generator{};
    std::string message{};
    ronac::Error_correction_level error_correction_level = ronac::Error_correction_level::MEDIUM;

    for(uint32_t i{1}; i < argc; i++)
    {
        if(std::strcmp(argv[i], "-m") == 0)
        {
            if(argc <= i + 1)
            {
                std::cerr << "ERROR::Missing message argument!\n";
                return -1;
            }

            message = argv[i + 1];
            i++;
        }
        else if(std::strcmp(argv[i], "-e") == 0)
        {
            if(argc <= i + 1)
            {
                std::cerr << "ERROR::Missing error correction level argument!\n";
                return -1;
            }

            switch(argv[i + 1][0])
            {
                case 'L':
                case 'l':
                    error_correction_level = ronac::Error_correction_level::LOW;
                    break;
                case 'M':
                case 'm':
                    error_correction_level = ronac::Error_correction_level::MEDIUM;
                    break;
                case 'Q':
                case 'q':
                    error_correction_level = ronac::Error_correction_level::QUARTER;
                    break;
                case 'H':
                case 'h':
                    error_correction_level = ronac::Error_correction_level::HIGH;
                    break;
                default:
                    std::cerr << "ERROR::Unknown error correction level.\n";
                    break;
            }
            i++;
        }
        else if(i == 1)
        {
            message = argv[i];
        }
    }

    if(message == "")
    {
        std::cerr << "ERROR::Missing message argument!\n";
        return - 1;
    }

    auto code = generator.Generate_qr_code(message, error_correction_level);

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

