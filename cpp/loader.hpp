#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

struct Image {
    int label;
    vector<double> pixels; // 784 values from 0.0 to 1.0
};

vector<Image> load_csv(string filepath, int limit = -1) {
    vector<Image> dataset;
    ifstream file(filepath);

    if (!file.is_open()) {
        cout << "Could not open file: " << filepath << "\n";
        return dataset;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string value;

        // First value is the digit label (0 to 9)
        getline(ss, value, ',');

        // Skip the header row if the CSV starts with text like "label,..."
        if (!isdigit(value[0])) continue;

        Image img;
        img.label = stoi(value);

        // Next 784 values are the pixels
        while (getline(ss, value, ',')) {
            double pixel = stod(value) / 255.0;
            img.pixels.push_back(pixel);
        }

        if (img.pixels.size() == 784) {
            dataset.push_back(img);
        }

        if (limit > 0 && dataset.size() >= limit) {
            break;
        }
    }

    return dataset;
}

void print_image(Image img) {
    cout << "Label: " << img.label << "\n";
    for (int row = 0; row < 28; row++) {
        for (int col = 0; col < 28; col++) {
            double val = img.pixels[row * 28 + col];
            if (val > 0.5) {
                cout << "#";
            } else if (val > 0.1) {
                cout << ".";
            } else {
                cout << " ";
            }
        }
        cout << "\n";
    }
}
