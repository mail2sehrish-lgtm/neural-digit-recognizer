#include <iostream>
#include "loader.hpp"
#include "network.hpp"

using namespace std;

int main() {
    vector<Image> test_data = load_csv("data/mnist_test.csv", 5);
    Network net;

    Image first = test_data[0];
    vector<double> output = net.forward(first.pixels);

    cout << "True Label: " << first.label << "\n\n";
    cout << "Untrained Network Output:\n";
    for (int i = 0; i < 10; i++) {
        cout << "Digit " << i << ": " << output[i] << "\n";
    }

    return 0;
}
