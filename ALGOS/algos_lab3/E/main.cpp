#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, W;
    if (!(std::cin >> n >> W)) {
        return 0;
    }

    std::vector<int> weights(n);
    std::vector<double> values(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> weights[i] >> values[i];
    }
    std::vector<double> pref((n + 1) * (W + 1), 0.0);
    for (int i = 0; i < n; ++i) {
        int wi = weights[i];
        double vi = values[i];
        int curr_row = (i + 1) * (W + 1);
        int prev_row = i * (W + 1);

        for (int c = 0; c <= W; ++c) {
            double val = pref[prev_row + c];
            if (c >= wi) {
                val = std::max(val, pref[prev_row + c - wi] + vi);
            }
            pref[curr_row + c] = val;
        }
    }
    std::vector<double> suff((n + 1) * (W + 1), 0.0);
    for (int i = n - 1; i >= 0; --i) {
        int wi = weights[i];
        double vi = values[i];
        int curr_row = i * (W + 1);
        int next_row = (i + 1) * (W + 1);

        for (int c = 0; c <= W; ++c) {
            double val = suff[next_row + c];
            if (c >= wi) {
                val = std::max(val, suff[next_row + c - wi] + vi);
            }
            suff[curr_row + c] = val;
        }
    }

    std::cout.precision(9);
    std::cout << std::fixed;

    for (int j = 0; j < n; ++j) {
        int pref_row = j * (W + 1);
        int suff_row = (j + 1) * (W + 1);
        double max_val = 0.0;

        for (int c = 0; c <= W; ++c) {
            max_val = std::max(max_val, pref[pref_row + c] + suff[suff_row + (W - c)]);
        }

        std::cout << max_val << "\n";
    }

    return 0;
}
