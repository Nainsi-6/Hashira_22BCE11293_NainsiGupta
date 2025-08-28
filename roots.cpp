#include <bits/stdc++.h>
#include <boost/multiprecision/cpp_int.hpp>
#include <nlohmann/json.hpp>
#include <fstream>

using namespace std;
using namespace boost::multiprecision;
using json = nlohmann::json;

// Function for Lagrange interpolation at x=0
cpp_int lagrangeInterpolationAtZero(const vector<int>& xs, const vector<cpp_int>& ys, int k) {
    cpp_int result = 0;

    for (int i = 0; i < k; i++) {
        cpp_int numerator = 1;
        cpp_int denominator = 1;

        for (int j = 0; j < k; j++) {
            if (i != j) {
                numerator *= -xs[j];                     // (0 - xj)
                denominator *= (xs[i] - xs[j]);          // (xi - xj)
            }
        }

        cpp_int term = ys[i] * numerator / denominator;
        result += term;
    }

    return result;
}

int main() {
    // Load JSON
    ifstream infile("testcase1.json");
    if (!infile.is_open()) {
        cerr << "Could not open testcase1.json" << endl;
        return 1;
    }

    json root;
    infile >> root;

    int n = root["keys"]["n"];
    int k = root["keys"]["k"];

    vector<int> xs;
    vector<cpp_int> ys;

    // Extract shares
    for (auto& [field, value] : root.items()) {
        if (field == "keys") continue;

        int x = stoi(field);
        int base = stoi(value["base"].get<string>());
        string valueStr = value["value"];

        cpp_int y(valueStr, base);  // construct big integer from string with base
        xs.push_back(x);
        ys.push_back(y);
    }

    // Use first k points
    vector<int> xPoints(xs.begin(), xs.begin() + k);
    vector<cpp_int> yPoints(ys.begin(), ys.begin() + k);

    cpp_int secret = lagrangeInterpolationAtZero(xPoints, yPoints, k);

    cout << "Recovered constant c = " << secret << endl;
}