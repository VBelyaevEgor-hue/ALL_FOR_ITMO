#include <iomanip>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long double a;
    std::cin >> n >> a;

    long double left = 0.0;
    long double right = a;
    long double ans_b = 0.0;

    for (int iter = 0; iter < 100; ++iter) {
        long double mid = (left + right) / 2.0;
        long double prev = a;
        long double curr = mid;
        bool ok = true;

        for (int i = 3; i <= n; ++i) {
            long double next = 2.0 * curr - prev + 2.0;
            if (next <= 0.0) {
                ok = false;
                break;
            }
            prev = curr;
            curr = next;
        }

        if (ok) {
            right = mid;
            ans_b = curr;
        } else {
            left = mid;
        }
    }

    std::cout << std::fixed << std::setprecision(2) << ans_b << '\n';

    return 0;
}