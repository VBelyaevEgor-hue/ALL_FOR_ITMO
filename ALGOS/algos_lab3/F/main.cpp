#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n;
    std::cin >> n;

    std::vector<long long> tails;

    for (int i = 0; i < n; i++) {
        long long x;
        std::cin >> x;

        auto it = std::lower_bound(tails.begin(), tails.end(), x);

        if (it == tails.end()) {
            tails.push_back(x);
        } else {
            *it = x;
        }
    }

    std::cout << tails.size() << "\n";

    return 0;
}
