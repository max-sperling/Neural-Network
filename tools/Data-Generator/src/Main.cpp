/**
 * @author Max Sperling
 */

#include <array>
#include <bitset>
#include <cstdint>
#include <ctime>
#include <iostream>

namespace {

void generate_xor(uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t in1 = rand() % 2;
        uint32_t in2 = rand() % 2;
        uint32_t res = in1 ^ in2;

        std::cout << "in: " << in1 << " " << in2 << "\n";
        std::cout << "out: " << res << "\n";
    }
    std::cout << std::flush;
}

void generate_mul(uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t in1 = rand() % 10;
        uint32_t in2 = rand() % 10;
        uint32_t res = in1 * in2;

        std::cout << "in: " << in1 << " " << in2 << "\n";
        std::cout << "out: " << res << "\n";
    }
    std::cout << std::flush;
}

} // namespace

int main(int argc, char* argv[])
{
    srand(static_cast<uint32_t>(time(nullptr)));

    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " <xor|mul> <count>" << std::endl;
        return 1;
    }

    std::string mode = argv[1];
    uint32_t count = strtoul(argv[2], nullptr, 10);

    if (mode == "xor")
    {
        generate_xor(count);
    }
    else if (mode == "mul")
    {
        generate_mul(count);
    }
    else
    {
        std::cerr << "Invalid argument. Use 'xor', 'mul' or 'div'." << std::endl;
        return 1;
    }

    return 0;
}
