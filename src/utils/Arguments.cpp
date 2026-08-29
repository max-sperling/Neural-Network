/**
 * @author Max Sperling
 */

#include "Arguments.hpp"

#include <sstream>
#include <iostream>

namespace utils {

namespace {

std::vector<uint32_t> parseTopology(const std::string& topoStr)
{
    std::vector<uint32_t> topoVec;
    std::stringstream stream(topoStr);
    while (!stream.eof())
    {
        uint32_t n = 0;
        stream >> n;
        topoVec.push_back(n);
    }
    return topoVec;
}

} // namespace

void Arguments::parseArguments(int argc, char* argv[])
{
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        if ((arg == "--net-topology" || arg == "-t") && i+1 < argc)
        {
            m_netTopology = parseTopology(argv[++i]);
        }
        else if ((arg == "--input-file" || arg == "-f") && i+1 < argc)
        {
            m_inputFile = argv[++i];
        }
        else if ((arg == "--learning-rate" || arg == "-l") && i+1 < argc)
        {
            try {
                auto learningRate = std::stod(argv[++i]);
                m_learningRate = learningRate;
            } catch (...) {
                std::cerr << "Learning rate must be a number, default is taken instead now" << std::endl;
            }
        }
        else if ((arg == "--verbosity-level" || arg == "-v") && i+1 < argc)
        {
            try {
                auto verbosity = std::stoi(argv[++i]);

                if (verbosity < 0 || verbosity > 2) {
                    std::cerr << "Verbosity level must be between 0 and 2, default is taken instead now" << std::endl;
                }
                else
                {
                    m_verbosityLevel = static_cast<uint32_t>(verbosity);
                }
            } catch (...) {
                std::cerr << "Verbosity level must be an integer, default is taken instead now" << std::endl;
            }
        }
    }

    if (m_netTopology.empty() || m_inputFile.empty()) {
        std::cerr << "Usage: " << argv[0] << "\n"
            << " -t <net-topology (e.g. '2 2 1')>\n -f <input-file (path)>\n"
            << " [-l <learning-rate (float)>]\n [-v <verbosity-level ([0..2])>]\n";
        std::exit(1);
    }
}

} // namespace utils
