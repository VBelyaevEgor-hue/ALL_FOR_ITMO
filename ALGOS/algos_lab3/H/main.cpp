#include <iostream>
#include <vector>
#include <algorithm>

const int pow3[10] = {1, 3, 9, 27, 81, 243, 729, 2187, 6561, 19683};

void dfs(int r, int c, int H, int W, const int* curr_v, int* next_v, std::vector<unsigned long long>& next_dp, unsigned long long ways) {
    if (r == H) {
        int nmask = 0;
        for (int i = 0; i < H; ++i) {
            nmask += next_v[i] * pow3[i];
        }
        next_dp[nmask] += ways;
        return;
    }
    if (curr_v[r] != 0) {
        next_v[r] = (curr_v[r] == 1) ? 0 : 1;
        dfs(r + 1, c, H, W, curr_v, next_v, next_dp, ways);
    } else {
        if (c + 2 < W) {
            next_v[r] = 2;
            dfs(r + 1, c, H, W, curr_v, next_v, next_dp, ways);
        }
        if (r + 2 < H && curr_v[r + 1] == 0 && curr_v[r + 2] == 0) {
            next_v[r] = 0;
            next_v[r + 1] = 0;
            next_v[r + 2] = 0;
            dfs(r + 3, c, H, W, curr_v, next_v, next_dp, ways);
        }
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    int H = std::min(n, m);
    int W = std::max(n, m);

    int total_states = pow3[H];
    std::vector<unsigned long long> dp(total_states, 0);
    std::vector<unsigned long long> next_dp(total_states, 0);
    dp[0] = 1;

    int curr_v[10];
    int next_v[10];

    for (int c = 0; c < W; ++c) {
        std::fill(next_dp.begin(), next_dp.end(), 0ULL);
        for (int mask = 0; mask < total_states; ++mask) {
            if (dp[mask] == 0) {
                continue;
            }
            unsigned long long ways = dp[mask];
            int temp = mask;
            for (int i = 0; i < H; ++i) {
                curr_v[i] = temp % 3;
                temp /= 3;
            }
            dfs(0, c, H, W, curr_v, next_v, next_dp, ways);
        }
        dp.swap(next_dp);
    }

    std::cout << dp[0] << '\n';

    return 0;
}
