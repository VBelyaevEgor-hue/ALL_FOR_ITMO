#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<char> trail(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> trail[i];
    }
    std::vector<int> dp(n, -1);
    dp[0] = 0;

    for (int i = 1; i < n; ++i) {
        if (trail[i] == 'w') {
            continue;
        }

        int max_prev = -1;
        if (i >= 1 && dp[i - 1] != -1) {
            max_prev = std::max(max_prev, dp[i - 1]);
        }
        if (i >= 3 && dp[i - 3] != -1) {
            max_prev = std::max(max_prev, dp[i - 3]);
        }
        if (i >= 5 && dp[i - 5] != -1) {
            max_prev = std::max(max_prev, dp[i - 5]);
        }

        if (max_prev != -1) {
            dp[i] = max_prev + (trail[i] == '"' ? 1 : 0);
        }
    }

    std::cout << dp[n - 1] << "\n";

    return 0;
}
