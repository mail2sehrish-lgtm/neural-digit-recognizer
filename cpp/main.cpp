#include <iostream>
#include "loader.hpp"

using namespace std;

int main() {
    vector<Image> test_data = load_csv("data/mnist_test.csv", 5);

    cout << "Loaded " << test_data.size() << " images.\n\n";

    if (!test_data.empty()) {
        print_image(test_data[0]);
    }

    return 0;
}
