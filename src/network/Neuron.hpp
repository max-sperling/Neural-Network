/**
 * @author Max Sperling
 */

#pragma once

#include "Edge.hpp"
#include "utils/Arguments.hpp"

#include <cstdint>
#include <stdfloat>
#include <string>
#include <vector>

namespace network {

class Layer;

/**
 * @brief A neuron is the smallest unit.
 *
 * Legend:
 * - x               ... Input value
 * - y               ... Output value (actual)
 * - ŷ               ... Output value (expected)
 * - w               ... Weight of edge
 * - n               ... Last neuron in layer or last layer in network
 * - [r,c]           ... Position in network
 *                        - r ... Index of layer within network (row)
 *                        - c ... Index of neuron within layer (column)
 * - {[r,c],[r+1,c]} ... Transition in network (from [r,c] to [r+1,c])
 * - Σ_{i=1}_{n}     ... Sum from i=1 until n
 * - ∂f/∂x           ... Partial derivative of f in respect to x
 * - A(x)            ... Activation function (Leaky ReLU, A(x) = (x > 0 ? x : α * x), α = 0.01)
 * - ∂A/∂x           ... Derivative of activation function (∂A/∂x = (x > 0 ? 1 : α), α = 0.01)
 * - E(y,ŷ)          ... Error function (E(y,ŷ) = 1/2(y-ŷ)²)
 * - ∂E/∂y           ... Derivative of error function (∂E/∂y = y-ŷ)
 * - α               ... Learning rate (constant)
 * - β               ... Momentum factor (constant)
 * - ^{t}            ... State at time t
 * - Δ               ... Difference value
 */
class Neuron
{
public:
    /**
     * @brief Construct a neuron
     * @param[in] args       ... Arguments
     * @param[in] index      ... Index within its layer
     * @param[in] numOutputs ... Number of output edges
     * @param[in] isBias     ... Indicates if bias node
     */
    Neuron(const utils::Arguments& args, int32_t index, uint32_t numOutputs, bool isBias = false);

    /**
     * @brief Set the output value
     * @param[in] val ... Output value
     */
    void setOutputVal(std::float64_t val);

    /**
     * @brief Get the output value
     * @return Output value
     */
    std::float64_t getOutputVal() const;

    /**
     * @brief Calculate output value
     *
     * Formula:
     * 
     * y_[r,c]
     *     = A(Σ_{i=1}_{n}(w_{[r-1,i],[r,c]} * y_[r-1,i]))
     *
     * @param[in] prevLayer ... Previous layer
     */
    void calcOutputVal(Layer& prevLayer);

    /**
     * @brief Calculate input gradient of output neuron
     *
     * Formula:
     * 
     * ∂E_{y_[r,n]}/∂x_[r,n]
     *     = ∂y_[r,n]/∂x_[r,n]    * ∂E_{y_[r,n]}/∂y_[r,n]
     *     = ∂A(x_[r,n])/∂x_[r,n] * (∂/∂y_[r,n] 1/2(y_[r,n]-ŷ_[r,n])²)
     *     = (x_[r,n] > 0 ? 1 : 0.01) * (y_[r,n] - ŷ_[r,n])
     *
     * @param[in] targetVal ... Expected results
     */
    void calcInpGradOutNeuron(std::float64_t targetVal);

    /**
     * @brief Calculate input gradient of hidden neuron
     *
     * Formula:
     * 
     * ∂E_{y_[r,c]}/∂x_[r,c]
     *     = ∂y_[r,c]/∂x_[r,c]    * ∂E_{y_[r,c]}/∂y_[r,c])
     *     = ∂A(x_[r,c])/∂x_[r,c] * Σ_{i=1}_{n}(∂E_{y_[r+1,i]}/∂y_[r,c])
     *     = (x_[r,c] > 0 ? 1 : 0.01) * Σ_{i=1}_{n}(∂x_[r+1,i]/∂y_[r,c] * ∂E_{y_[r+1,i]}/∂x_[r+1,i])
     *     = (x_[r,c] > 0 ? 1 : 0.01) * Σ_{i=1}_{n}(w_{[r,c],[r+1,i]} * ∂E_{y_[r+1,i]}/∂x_[r+1,i])
     *
     * @param[in] nextLayer ... Next layer
     */
    void calcInpGradHidNeuron(Layer& nextLayer);

    /**
     * @brief Update input weights (with momentum)
     *
     * Formula:
     *
     * w_{[r-1,c_1],[r,c_2]}^{t}
     *     = w_{[r-1,c_1],[r,c_2]}^{t-1} + Δw_{[r-1,c_1],[r,c_2]}^{t}
     *
     * Δw_{[r-1,c_1],[r,c_2]}^{t}
     *     = - α * (∂E_{y_[r,c_2]}/∂w_{[r-1,c_1],[r,c_2]})^{t} + β * Δw_{[r-1,c_1],[r,c_2]}^{t-1}
     * 
     * (∂E_{y_[r,c_2]}/∂w_{[r-1,c_1],[r,c_2]})^{t}
     *     = (∂x_[r,c_2]/∂w_{[r-1,c_1],[r,c_2]})^{t} * (∂E_{y_[r,c_2]}/∂x_[r,c_2])^{t}
     *     = x_[r,c_2]^{t} * (∂E_{y_[r,c_2]}/∂x_[r,c_2])^{t}
     *
     * @param[in] prevLayer ... Previous layer
     */
    void updateInputWeights(Layer& prevLayer);

    /**
     * @brief Set the weight of an outgoing edge
     * @param[in] index  ... Index of the outgoing edge
     * @param[in] weight ... New weight
     */
    void setOutgoingWeight(uint32_t index, std::float64_t weight);

    /**
     * @brief Get number of outgoing edges
     * @return Number of outgoing edges
     */
    uint32_t getNumOutputs() const;

    /**
     * @brief Provide the current neuron states
     * @return Current neuron states
     */
    std::string toString() const;

private:
    const utils::Arguments& m_args;
    int32_t m_index;
    std::vector<Edge> m_outputEdges;
    std::float64_t m_outputVal;
    std::float64_t m_inputGradient;
};

} // namespace network
