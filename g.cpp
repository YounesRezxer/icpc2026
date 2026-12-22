#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<double> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];

    sort(p.begin(), p.end(), greater<double>());

    vector<double> dp(n + 1, 0.0);
    dp[0] = 1.0;

    double answer = 0.0;

    for (int s = 1; s <= n; s++) {
        double prob = p[s - 1];

        for (int j = s; j >= 1; j--) {
            dp[j] = dp[j] * (1.0 - prob) + dp[j - 1] * prob;
        }
        dp[0] *= (1.0 - prob);

        if (s >= k) {
            int needSweet = (s + k + 1) / 2; // ceil((s + k) / 2)
            double curProb = 0.0;

            for (int j = needSweet; j <= s; j++) {
                curProb += dp[j];
            }

            answer = max(answer, curProb);
        }
    }

    cout << fixed << setprecision(10) << answer << '\n';
    return 0;
}