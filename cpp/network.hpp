#pragma once

#include <vector>
#include <cmath>
#include <cstdlib>

using namespace std;

double sigmoid(double z) {
    return 1.0 / (1.0 + exp(-z));
}

struct Layer {
    int input_size;
    int output_size;
    vector<vector<double>> weights; // [output_size][input_size]
    vector<double> biases;          // [output_size]

    Layer(int in_size, int out_size) {
        input_size = in_size;
        output_size = out_size;

        weights.resize(output_size, vector<double>(input_size));
        biases.resize(output_size, 0.0);

        // Initialize weights to small random values between -0.5 and 0.5
        for (int i = 0; i < output_size; i++) {
            for (int j = 0; j < input_size; j++) {
                double r = (double)rand() / RAND_MAX; // 0.0 to 1.0
                weights[i][j] = r - 0.5;
            }
        }
    }

    vector<double> forward(const vector<double>& inputs) {
        vector<double> outputs(output_size);

        for (int i = 0; i < output_size; i++) {
            double sum = biases[i];
            for (int j = 0; j < input_size; j++) {
                sum += weights[i][j] * inputs[j];
            }
            outputs[i] = sigmoid(sum);
        }

        return outputs;
    }
};

struct Network {
    vector<Layer> layers;

    Network() {
        srand(42); // Fixed seed so random weights are reproducible
        layers.push_back(Layer(784, 16));
        layers.push_back(Layer(16, 16));
        layers.push_back(Layer(16, 10));
    }

    vector<double> forward(vector<double> inputs) {
        vector<double> current = inputs;
        for (int i = 0; i < layers.size(); i++) {
            current = layers[i].forward(current);
        }
        return current;
    }
};
