#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<pair<long long, long long>> intervals(m);
    long long minL = (long long)4e18;
    long long maxR = -1;

    for (int i = 0; i < m; i++) {
        long long l, r;
        cin >> l >> r;
        intervals[i] = {l, r};
        minL = min(minL, l);
        maxR = max(maxR, r);
    }

    sort(intervals.begin(), intervals.end());

    auto can = [&](long long D) -> bool {
        long long placed = 0;
        long long last = 0;
        bool hasLast = false;

        for (auto [l, r] : intervals) {
            if (placed >= n) return true;

            long long start;

            if (!hasLast) {
                start = l;
            } else {
                long long need = last + D;

                if (need <= l) {
                    start = l;
                } else if (need <= r) {
                    start = need;
                } else {
                    continue;
                }
            }

            long long cnt = (r - start) / D + 1;

            if (cnt > n - placed) {
                cnt = n - placed;
            }

            placed += cnt;
            last = start + (cnt - 1) * D;
            hasLast = true;
        }

        return placed >= n;
    };

    long long lo = 1;
    long long hi = maxR - minL;
    long long answer = 0;

    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;

        if (can(mid)) {
            answer = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    cout << answer << '\n';
    return 0;
}