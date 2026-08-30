/**
 * @author Max Sperling
 */

#pragma once

#include "Neuron.hpp"

#include <optional>
#include <string>
#include <vector>

namespace network {

/**
 * @brief A layer consists of neurons.
 * 
 * It can be an input, a hidden or an output layer.
 */
class Layer
{
public:
    enum Type
    {
        UNDEF, INPUT, HIDDEN, OUTPUT
    };

    /**
     * @brief Construct a layer
     * @param[in] args       ... Arguments
     * @param[in] type       ... Type of the layer
     * @param[in] numOutputs ... Number of output edges (per neuron)
     */
    Layer(const utils::Arguments& args, Type type, uint32_t numOutputs);

    /**
     * @brief Add neuron to the layer
     */
    void addNeuron();

    /**
     * @brief Get neuron by position
     * @param[in] position ... Position of the neuron
     * @return Neuron at position
     */
    Neuron& at(uint32_t position);

    /**
     * @brief Get the size of the layer (without bias)
     * @return Size of the layer
     */
    uint32_t size() const;

    /**
     * @brief Get the number of outputs per neuron in this layer
     * @return Number of outputs
     */
    uint32_t getNumOutputs() const;

    /**
     * @brief Get the bias of the layer
     * @return Bias neuron (if existent)
     */
    std::optional<Neuron>& getBias();

    /**
     * @brief Provide the current layer states
     * @return Current layer states
     */
    std::string toString() const;

private:
    const utils::Arguments& m_args;
    uint32_t m_numOutputs;
    std::vector<Neuron> m_neurons;
    std::optional<Neuron> m_bias;
};

} // namespace network
