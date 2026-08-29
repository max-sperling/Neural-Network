/**
 * @author Max Sperling
 */

#pragma once

#include <cstdint>
#include <stdfloat>
#include <string>
#include <vector>

namespace utils {

class Arguments
{
public:
    void parseArguments(int argc, char* argv[]);

    std::vector<uint32_t> m_netTopology;
    std::string m_inputFile;
    uint32_t m_verbosityLevel{0};
    std::float64_t m_learningRate{0.05};
};

} // namespace utils
