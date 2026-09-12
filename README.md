# Neural-Network

## Description

Feed-forward neural network (FNN) aka Multilayer perceptron (MLP)

- Mesh type: Fully connected (Between layers)
- Activation function: Leaky ReLU (Non-linear, Range: (-∞, ∞))
- Initialization method: He Kaiming (Variance scaling)
- Training method: Backpropagation

## Requirements

- CMake (Version >= 3.20)
- C++-Compiler (Standard >= C++23)

## Build

- "Data-Generator": cmake -H"tools/Data-Generator" -B"build/Data-Generator"
- "Neural-Network": cmake -H"." -B"build/Neural-Network"

## Run

1. "Data-Generator": {app} {mode} {count} \> {datafile}
2. "Neural-Network": {app} --topo {topology} --file {filepath} \[--verbosity {level}\] \> {resultfile}

### Verbosity levels

- `0`: Only the minimal output
- `1`: Basic info per epoch
- `2`: Detailed info per epoch

### XOR

... an example for a classification.

```
$ ./Data-Generator xor 10000 > data.txt
$ ./Neural-Network --topo "2 2 1" --file data.txt -l 0.05 > results.txt
```

### MUL

... an example for a regression.

```
$ ./Data-Generator mul 1000000 > data.txt
$ ./Neural-Network --topo "2 16 8 1" --file data.txt -l 0.0001 > results.txt
```

### Disclaimer

- Make sure the input/output nodes match the generated training data.
